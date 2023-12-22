#pragma once

#include "Engine/Component.h"

class WaveSpawnerComponent : public MyEngine::Component {
public:
	void Init(rapidjson::Value& serializedData) override;
	void RenderGUI() override;
	void Update(float deltaTime) override;
	void SpawnEnemy(std::string& enemyType, int& enemyHealth, float& enemySpeed);
	std::string GenerateRandomName(const std::string& baseName);
	void KeyEvent(SDL_Event& event);
	void StartSpawner(std::vector<std::vector<glm::dvec3>> waypoints);
	std::vector<glm::dvec3> SelectRandomPath();
	void MinionDied();

	struct Wave {
		std::string enemyType;
		int enemyCount;
		float spawnInterval;
		int health;
		float speed;
	};

private:
	float spawnInterval = 0.0f;
	int aliveMinions = 0;
	float timeSinceLastSpawn = 0.0f;
	std::vector<std::vector<glm::dvec3>> waypoints;
	std::vector<Wave> waves;
	int currentWaveIndex;
	int enemiesSpawnedInCurrentWave = 0;
	bool spawningWave = false;
	bool waitingForNextWave = true;
	float waveDelayTimer = 0.0f;
	float waveDelayDuration = 10.0f;
	glm::vec3 spawnPoint = glm::vec3(0, 0, 0);
	bool isStarted = false;
};