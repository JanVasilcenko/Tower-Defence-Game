#include "WaveSpawnerComponent.h"

#include "Engine/MyEngine.h"
#include "MinionController.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentPhysicsBody.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/EventManager.h"
#include "rapidjson/filereadstream.h"

#include <chrono>
#include <random>

void WaveSpawnerComponent::Init(rapidjson::Value& serializedData) {
	EventManager& eventManager = EventManager::getInstance();

	eventManager.startListening("ResetGame", [this](const EventManager::EventData& data) {
		Reset();
	});

	eventManager.startListening("GameOver", [this](const EventManager::EventData& data) {
		isGameActive = false;
	});

	eventManager.startListening("MinionDied", [this](const EventManager::EventData& data) {
		MinionDied();
	});

	eventManager.startListening("WaypointsCreated", [this](const EventManager::EventData& data) {
		StartSpawner(data.routes);
	});

	if (serializedData.HasMember("waitTimeBetweenWaves")) {
		waveDelayDuration = serializedData["waitTimeBetweenWaves"].GetFloat();
	}

	if (serializedData.HasMember("dynamicallyGeneratedWaves")) {
		dynamicWaveGeneration = serializedData["dynamicallyGeneratedWaves"].GetBool();
	}

	if (!dynamicWaveGeneration) {
		DeserializeWaves(serializedData);
	}
	else {
		DeserializeTemplateWaves();
	}

	timeSinceLastSpawn = 0.0f;
}

void WaveSpawnerComponent::Update(float deltaTime) {

	if (!isGameActive || !isStarted) return;

	if (dynamicWaveGeneration && currentWaveIndex >= waves.size()) {
		GenerateNewWave();
	}

	Wave& currentWave = waves[currentWaveIndex];

	if (waitingForNextWave) {
		HandleWaveDelay(deltaTime);
		return;
	}

	SpawnEnemies(deltaTime);
	CheckWaveCompletion();
}

void WaveSpawnerComponent::GenerateNewWave() {
	static std::random_device rd;
	static std::mt19937 rng(rd());

	std::uniform_int_distribution<size_t> templateDist(0, wavesTemplates.size() - 1);
	const Wave& selectedTemplate = wavesTemplates[templateDist(rng)];

	Wave newWave;

	newWave.enemyType = selectedTemplate.enemyType;

	const int maxEnemyCount = 50;
	newWave.enemyCount = std::min(selectedTemplate.enemyCount + currentWaveIndex, maxEnemyCount);

	newWave.spawnInterval = selectedTemplate.spawnInterval;

	float healthScalingFactor = 1.0f + 0.10f * currentWaveIndex;
	newWave.health = static_cast<int>(selectedTemplate.health * healthScalingFactor);

	float speedScalingFactor = 1.0f + 0.05f * currentWaveIndex;
	newWave.speed = std::min(selectedTemplate.speed * speedScalingFactor, 1.0f);

	float coinsScalingFactor = 1.0f + 0.20f * currentWaveIndex;
	newWave.coinsToDropPerMinion = static_cast<int>(selectedTemplate.coinsToDropPerMinion * coinsScalingFactor);

	float attackScalingFactor = 1.0f + 0.05f * currentWaveIndex;
	newWave.minionAttack = static_cast<int>(selectedTemplate.minionAttack * attackScalingFactor);

	waves.push_back(newWave);
}

void WaveSpawnerComponent::CheckWaveCompletion() {
	Wave& currentWave = waves[currentWaveIndex];

	if (aliveMinions == 0 && enemiesSpawnedInCurrentWave == currentWave.enemyCount) {
		currentWaveIndex++;
		waitingForNextWave = true;
		waveDelayTimer = 0.0f;
	}
}

void WaveSpawnerComponent::SpawnEnemies(float deltaTime) {
	Wave& currentWave = waves[currentWaveIndex];
	timeSinceLastSpawn += deltaTime;

	if (enemiesSpawnedInCurrentWave < currentWave.enemyCount && timeSinceLastSpawn >= currentWave.spawnInterval) {
		SpawnEnemy(currentWave.enemyType, currentWave.health, currentWave.speed, currentWave.coinsToDropPerMinion, currentWave.minionAttack);
		timeSinceLastSpawn = 0.0f;
		enemiesSpawnedInCurrentWave++;
	}
}

void WaveSpawnerComponent::HandleWaveDelay(float deltaTime) {
	waveDelayTimer += deltaTime;
	if (waveDelayTimer < waveDelayDuration) return;

	enemiesSpawnedInCurrentWave = 0;
	waitingForNextWave = false;
	waveDelayTimer = 0.0f;
}

void WaveSpawnerComponent::DeserializeWaves(rapidjson::Value& serializedData) {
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

			if (singleWavedata.HasMember("coinsPerMinion")) {
				newWave.coinsToDropPerMinion = singleWavedata["coinsPerMinion"].GetInt();
			}

			if (singleWavedata.HasMember("minionAttack")) {
				newWave.minionAttack = singleWavedata["minionAttack"].GetInt();
			}

			waves.push_back(newWave);
		}
	}
}

void WaveSpawnerComponent::StartSpawner(std::vector<std::vector<glm::dvec3>> waypoints) {
	this->waypoints = waypoints;
	isStarted = true;
}

void WaveSpawnerComponent::MinionDied() {
	aliveMinions--;
}

void WaveSpawnerComponent::SpawnEnemy(std::string& enemyType, int& enemyHealth, float& enemySpeed, int& coinsToDrop, int& minionAttack) {
	std::pair<std::shared_ptr<MyEngine::GameObject>, std::vector<glm::dvec3>> result = CreateMinionGameObject(enemyType);
	ConfigureMinionPhysics(result.first);
	InitializeMinionController(result.first, enemyType, enemyHealth, enemySpeed, coinsToDrop, minionAttack, result.second);
	enemies[result.first->GetName()] = result.first;
	aliveMinions++;
}

std::pair<std::shared_ptr<MyEngine::GameObject>, std::vector<glm::dvec3>> WaveSpawnerComponent::CreateMinionGameObject(const std::string& minionType) {
	auto engine = MyEngine::Engine::GetInstance();
	auto minionGameObject = engine->CreateGameObject(GenerateRandomName(minionType), this->GetGameObject()).lock();

	auto randomPath = SelectRandomPath();
	spawnPoint = glm::vec3(randomPath.front().x - 1, randomPath.front().y, 0);  //Offset by 1
	minionGameObject->SetPosition(spawnPoint);

	return { minionGameObject, randomPath };
}

void WaveSpawnerComponent::ConfigureMinionPhysics(std::shared_ptr<MyEngine::GameObject>& minionGameObject) {
	auto physicsBody = minionGameObject->CreateComponent<ComponentPhysicsBody>().lock();
	physicsBody->CreateBody(static_cast<b2BodyType>(2), true, { 10, 10 });
	physicsBody->setGravityScale(0);
}

void WaveSpawnerComponent::InitializeMinionController(const std::shared_ptr<MyEngine::GameObject>& minionGameObject, std::string& minionType, int minionHealth, float minionSpeed, int coinsToDrop, int minionAttack, std::vector<glm::dvec3>& randomPath) {
	auto minionController = minionGameObject->CreateComponent<MinionController>().lock();
	minionController->SetupEnemy(minionType, minionHealth, minionSpeed, coinsToDrop, minionAttack);
	minionController->SetWaypoints(randomPath);
}

std::string WaveSpawnerComponent::GenerateRandomName(const std::string& baseName) {
	auto now = std::chrono::system_clock::now();
	auto duration = now.time_since_epoch();
	auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();

	std::mt19937 rng(millis);
	std::uniform_int_distribution<int> dist(0, 9999);
	int randomNum = dist(rng);

	// Combine the base name, time, and random number
	return "Enemy_" + baseName + "_" + std::to_string(millis) + "_" + std::to_string(randomNum);
}

std::vector<glm::dvec3> WaveSpawnerComponent::SelectRandomPath() {
	if (waypoints.empty()) return std::vector<glm::dvec3>();

	std::random_device rd;
	std::mt19937 mt(rd());
	std::uniform_int_distribution<size_t> dist(0, waypoints.size() - 1);
	return waypoints[dist(mt)];
}

void WaveSpawnerComponent::KeyEvent(SDL_Event& event) {
	if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_e && waitingForNextWave)
	{
		enemiesSpawnedInCurrentWave = 0;
		waitingForNextWave = false;
		waveDelayTimer = 0.0f;
	}
}

void WaveSpawnerComponent::Reset() {
	currentWaveIndex = 0;

	isGameActive = true;
	waitingForNextWave = true;
	spawningWave = false;

	waveDelayTimer = 0.0f;
	timeSinceLastSpawn = 0.0f;
	enemiesSpawnedInCurrentWave = 0;

	aliveMinions = 0;
}

void WaveSpawnerComponent::RenderGUI() {
	bool open = true;

	ImVec2 displaySize = ImGui::GetIO().DisplaySize;

	ImVec2 windowPos = ImVec2((displaySize.x + 400) / 2, 0);

	ImGui::SetNextWindowPos(windowPos);
	ImGui::SetNextWindowSize(ImVec2(500, 40));
	ImGui::SetNextWindowBgAlpha(0.0f);

	ImGui::Begin("#WaveCounter", &open,
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoInputs);

	std::string displayText = "Next wave: ";
	if (waitingForNextWave && isGameActive) {
		int remainingTime = static_cast<int>(waveDelayDuration - waveDelayTimer);
		displayText += std::to_string(remainingTime) + "s";
		displayText += "\nSkip: e";
	}
	else {
		displayText += "~";
	}

	ImGui::Text(displayText.c_str());
	ImGui::End();
}

void WaveSpawnerComponent::DeserializeTemplateWaves() {
	FILE* fp = fopen("data/wave_templates.json", "rb");

	char readBuffer[65536];
	rapidjson::FileReadStream is(fp, readBuffer, sizeof(readBuffer));

	rapidjson::Document doc;
	doc.ParseStream(is);
	fclose(fp);

	const auto& templates = doc["waveTemplates"];
	for (const auto& templateObj : templates.GetArray()) {
		Wave newWave;
		if (templateObj.HasMember("enemyType")) {
			newWave.enemyType = templateObj["enemyType"].GetString();
		}

		if (templateObj.HasMember("enemyCount")) {
			newWave.enemyCount = templateObj["enemyCount"].GetInt();
		}

		if (templateObj.HasMember("spawnInterval")) {
			newWave.spawnInterval = templateObj["spawnInterval"].GetFloat();
		}

		if (templateObj.HasMember("health")) {
			newWave.health = templateObj["health"].GetInt();
		}

		if (templateObj.HasMember("speed")) {
			newWave.speed = templateObj["speed"].GetFloat();
		}

		if (templateObj.HasMember("minionAttack")) {
			newWave.minionAttack = templateObj["minionAttack"].GetInt();
		}

		if (templateObj.HasMember("coinsPerMinion")) {
			newWave.coinsToDropPerMinion = templateObj["coinsPerMinion"].GetInt();
		}

		wavesTemplates.push_back(newWave);
	}
}