#pragma once

#include "Engine/Component.h"

class WaveSpawnerComponent : public MyEngine::Component {
public:
	void Init(rapidjson::Value& serializedData) override;
	void DeserializeWaves(rapidjson::Value& serializedData);
	void HandleWaveDelay(float deltaTime);
	void SpawnEnemies(float deltaTime);
	void CheckWaveCompletion();
	void RenderGUI() override;
	void Update(float deltaTime) override;
	void SpawnEnemy(std::string& enemyType, int& enemyHealth, float& enemySpeed, int& coinsToDrop, int& minionAttack);
	std::string GenerateRandomName(const std::string& baseName);
	void KeyEvent(SDL_Event& event);
	void StartSpawner(std::vector<std::vector<glm::dvec3>> waypoints);
	std::vector<glm::dvec3> SelectRandomPath();
	std::pair<std::shared_ptr<MyEngine::GameObject>, std::vector<glm::dvec3>> CreateMinionGameObject(const std::string& minionType);
	void ConfigureMinionPhysics(std::shared_ptr<MyEngine::GameObject>& minionGameObject);
	void InitializeMinionController(const std::shared_ptr<MyEngine::GameObject>& minionGameObject, std::string& minionType, int minionHealth, float minionSpeed, int coinsToDrop, int minionAttack, std::vector<glm::dvec3>& randomPath);
	void MinionDied();
	void Reset();
	void GenerateNewWave();
	void DeserializeTemplateWaves();

	struct Wave {
		std::string enemyType;
		int enemyCount;
		float spawnInterval;
		int health;
		float speed;
		int coinsToDropPerMinion;
		int minionAttack;
	};
	std::map<std::string, std::weak_ptr<MyEngine::GameObject>> enemies;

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
	bool isGameActive = true;
	bool dynamicWaveGeneration = false;

	std::vector<Wave> wavesTemplates;

	int initialEnemyCount = 5;
	float initialSpawnInterval = 0.5f;
	int initialHealth = 1;
	float initialSpeed = 0.6f;
	int initialCoins = 1;
	int initialMinionAttack = 1;
};