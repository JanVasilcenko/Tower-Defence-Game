#pragma once

#include "Engine/Component.h"

class WaveSpawnerComponent : public MyEngine::Component {
public:
	void Init(rapidjson::Value& serializedData) override;
	void Update(float deltaTime) override;
	void SpawnEnemy(std::string& enemyType, int& enemyHealth, float& enemySpeed);
	std::string GenerateRandomName(const std::string& baseName);
	void KeyEvent(SDL_Event& event);

	struct Wave {
		std::string enemyType;
		int enemyCount;
		float spawnInterval;
		int health;
		float speed;
	};

private:
	float spawnInterval = 0.0f;
	float timeSinceLastSpawn = 0.0f;
	std::vector<glm::vec2> waypoints;
	std::vector<Wave> waves;
	int currentWaveIndex;
	int enemiesSpawnedInCurrentWave = 0;
	bool spawningWave = false;
	bool waitingForNextWave = false;
	float waveDelayTimer = 0.0f;
	float waveDelayDuration = 10.0f;
	glm::vec3 spawnPoint = glm::vec3(500, 100, 0);
};