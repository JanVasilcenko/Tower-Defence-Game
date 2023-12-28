#pragma once
#include "Engine/Component.h"


class TowerController : public MyEngine::Component {

	void Init(rapidjson::Value&) override;
	void Update(float deltaTime) override;

public:
	std::vector<std::shared_ptr<MyEngine::GameObject>> components;
	std::shared_ptr<MyEngine::GameObject> currentShot;
	bool _canShoot = true;
	bool _reload = false;
	rapidjson::Value shotData;
	std::vector<std::weak_ptr<MyEngine::GameObject>> testEnemies;
	std::shared_ptr<MyEngine::GameObject> _target;
	bool destroyEnemy = false;
	int shot_counter = 0;
	bool IsInactive = true;

private:
	std::string _type;
	float _range;
	float _reloadTime;
	float _timer = 0.0f;

	void Shoot(float deltaTime);
	void Reload(float deltaTimer);
	void GenerateNewShot();
	bool CheckForEnemies();
	void SetTarget();
	
	glm::vec2 t_move = glm::vec2(0.f, 0.f);
	glm::vec2 s_move = glm::vec2(0.f, 0.f);
	float timer = 0.0f;

	// All test stuff - REMEMBER TO REMOVE
	void CreateTestEnemy();
	void UpdateEnemy(float);

};

