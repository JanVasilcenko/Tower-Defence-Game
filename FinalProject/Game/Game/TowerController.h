#pragma once
#include "Engine/Component.h"

class TowerController : public MyEngine::Component {

	void Init(rapidjson::Value&) override;
	void Update(float deltaTime) override;
	std::vector<glm::vec3> DeserializeOffsets(rapidjson::Value& arrayData);
	std::vector<std::string> DeserializeArray(rapidjson::Value& arrayData);

private:
	std::string _atlas;
	std::vector<std::string> _sprites;
	std::vector<std::string> _names;
	std::vector<glm::vec3> _offsets;
	void GenerateTowerComponents(std::string atlas, std::vector<std::string> sprites, std::vector<std::string> names, std::vector<glm::vec3> offsets);
	std::vector<std::shared_ptr<MyEngine::GameObject>> components;
	std::vector<std::shared_ptr<MyEngine::GameObject>> shots;
	void Shooting(float deltaTime);
	void GenerateNewShot(glm::vec3 origin_pos);
	void TestEnemy();
	int shot_counter= 0;
	glm::vec2 t_move = glm::vec2(0.f, 0.f);
	glm::vec2 s_move = glm::vec2(0.f, 0.f);
	float timer = 0.0f;

	// All test stuff - REMEMBER TO REMOVE
	std::shared_ptr<MyEngine::GameObject> _enemy;
	bool destroyEnemy = false;
	int animation = 54;
};
