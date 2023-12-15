#include "WaveSpawnerComponent.h"

#include "Engine/MyEngine.h"
#include "MinionController.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentPhysicsBody.h"
#include "Engine/Components/ComponentRendererSprite.h"

#include <chrono>
#include <random>

void WaveSpawnerComponent::Init(rapidjson::Value& serializedData) {
	if (serializedData.HasMember("waves") && serializedData["waves"].IsArray()) {
		const auto& rawWavesData = serializedData["waves"];

		for (size_t i = 0; i < rawWavesData.Size(); i++) {
			const auto& singleWavedata = rawWavesData[i];

			Wave newWave;

			if (singleWavedata.HasMember("enemyType")) {
				newWave.enemyType = singleWavedata["enemyType"].GetString();
			}

			if (singleWavedata.HasMember("enemyCount")) {
				newWave.enemyCount = singleWavedata["enemyCount"].GetInt();
			}

			if (singleWavedata.HasMember("spawnInterval")) {
				newWave.spawnInterval = singleWavedata["spawnInterval"].GetFloat();
			}

			if (singleWavedata.HasMember("health")) {
				newWave.health = singleWavedata["health"].GetInt();
			}

			if (singleWavedata.HasMember("speed")) {
				newWave.speed = singleWavedata["speed"].GetFloat();
			}

			waves.push_back(newWave);
		}
	}

	timeSinceLastSpawn = 0.0f;

	waypoints.push_back(glm::vec2(-100, 100));
	waypoints.push_back(glm::vec2(-100, 400));
	waypoints.push_back(glm::vec2(500, 400));
	waypoints.push_back(glm::vec2(500, 500));
	waypoints.push_back(glm::vec2(-300, 500));
}

void WaveSpawnerComponent::Update(float deltaTime) {
	if (currentWaveIndex >= waves.size()) return;

	if (waitingForNextWave) {
		waveDelayTimer += deltaTime;
		if (waveDelayTimer >= waveDelayDuration) {
			currentWaveIndex++;
			enemiesSpawnedInCurrentWave = 0;
			waitingForNextWave = false;
		}
		return;
	}

	Wave& currentWave = waves[currentWaveIndex];
	timeSinceLastSpawn += deltaTime;

	if (enemiesSpawnedInCurrentWave < currentWave.enemyCount && timeSinceLastSpawn >= currentWave.spawnInterval) {
		SpawnEnemy(currentWave.enemyType, currentWave.health, currentWave.speed);
		timeSinceLastSpawn = 0.0f;
		enemiesSpawnedInCurrentWave++;

		if (enemiesSpawnedInCurrentWave >= currentWave.enemyCount) {
			waitingForNextWave = true;
			waveDelayTimer = 0.0f;
		}
	}
}

void WaveSpawnerComponent::SpawnEnemy(std::string& enemyType, int& enemyHealth, float& enemySpeed) {
	auto engine = MyEngine::Engine::GetInstance();
	auto enemyGameobject = engine->CreateGameObject(GenerateRandomName(enemyType), this->GetGameObject()).lock();
	enemyGameobject->SetPosition(spawnPoint);

	auto physicsBody = enemyGameobject->CreateComponent<ComponentPhysicsBody>().lock();
	physicsBody->CreateBody(static_cast<b2BodyType>(1), true, {10,10});

	auto enemyController = enemyGameobject->CreateComponent<MinionController>().lock();
	enemyController->SetupEnemy(enemyType, enemyHealth, enemySpeed);
	enemyController->SetWaypoints(waypoints);
}

std::string WaveSpawnerComponent::GenerateRandomName(const std::string& baseName) {
	auto now = std::chrono::system_clock::now();
	auto duration = now.time_since_epoch();
	auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();

	std::mt19937 rng(millis);
	std::uniform_int_distribution<int> dist(0, 9999);
	int randomNum = dist(rng);

	// Combine the base name, time, and random number
	return baseName + "_" + std::to_string(millis) + "_" + std::to_string(randomNum);
}

void WaveSpawnerComponent::KeyEvent(SDL_Event& event) {
	if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_e && waitingForNextWave)
	{
		currentWaveIndex++;
		enemiesSpawnedInCurrentWave = 0;
		waitingForNextWave = false;
		waveDelayTimer = 0.0f;
	}
}