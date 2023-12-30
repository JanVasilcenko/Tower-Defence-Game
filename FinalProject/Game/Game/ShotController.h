#pragma once
#include "Engine/Component.h"
#include "TowerController.h"
#include "WaveSpawnerComponent.h"

class ShotController : public MyEngine::Component {

	
	void Update(float deltaTime) override;
	void Aim(std::shared_ptr<MyEngine::GameObject> enemy, float deltaTime);
	void OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) override;
	void OnCollisionEnd(ComponentPhysicsBody* other, b2Manifold* manifold) override;

public:
	void Init(rapidjson::Value&) override;
	glm::vec3 original_position;
	glm::vec2 targetPos;
	bool _shoot = false;
	bool _collision = false;
	int _damage;
private:
	glm::quat angleAxis(float angle, const glm::vec3& axis);

	std::weak_ptr<WaveSpawnerComponent> _waveSpawner;
	std::string targetName;
	bool _startAiming = false;
	bool _initializeAim = false;
	bool _moveBody;
	glm::vec3 _offset;
	float _speed;
	std::weak_ptr<TowerController> _tower;
};