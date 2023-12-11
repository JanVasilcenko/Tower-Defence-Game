#pragma once
#include "Engine/Component.h"

class TowerController : public MyEngine::Component {

	void Init(rapidjson::Value&) override;
	void Update(float deltaTime) override;
	std::vector<glm::vec3> DeserializeOffsets(rapidjson::Value& arrayData);
	std::vector<std::string> DeserializeArray(rapidjson::Value& arrayData);

private:
	// std::shared_ptr<MyEngine::GameObject> _shot;
	void GenerateTowerComponents(std::string atlas, std::vector<std::string> sprites, std::vector<std::string> names, std::vector<glm::vec3> offsets);
	std::shared_ptr<MyEngine::GameObject> _shot;
	void Shoot();
	void GenerateNewShot();
	void TestEnemy();
	float timer = 0.0f;
};
