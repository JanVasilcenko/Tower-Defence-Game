#pragma once
#include "Engine/Component.h"
#include "TowerController.h"

class ShotController : public MyEngine::Component {

	
	void Update(float deltaTime) override;
	void Aim(std::weak_ptr<MyEngine::GameObject> enemy);
	void OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) override;
	void OnCollisionEnd(ComponentPhysicsBody* other, b2Manifold* manifold) override;

public:
	void Init(rapidjson::Value&) override;
	glm::vec3 original_position;
	glm::vec2 targetPos;
	bool _shoot = false;
	bool _collision = false;
private:
	std::shared_ptr<MyEngine::GameObject> enemy;
	float _speed;
	std::weak_ptr<TowerController> _tower;
};