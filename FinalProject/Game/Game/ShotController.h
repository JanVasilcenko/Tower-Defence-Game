#pragma once
#include "Engine/Component.h"
#include "TowerController.h"

class ShotController : public MyEngine::Component {

	void Init(rapidjson::Value&) override;
	void Update(float deltaTime) override;
	void Aim(std::weak_ptr<MyEngine::GameObject> enemy);
	void OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) override;
	void OnCollisionEnd(ComponentPhysicsBody* other, b2Manifold* manifold) override;

public:
	glm::vec3 original_position;
	bool _shoot = false;
	bool _collision = false;
private:
	float _speed;
	std::weak_ptr<TowerController> _tower;
};