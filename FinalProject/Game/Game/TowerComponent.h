#pragma once
#include "Engine/Component.h"
#include "TowerController.h"

class TowerComponent : public MyEngine::Component {

	void Init(rapidjson::Value&) override;
	void Update(float deltaTime) override;
	void ShootingAnimation(float);
	
public:
	glm::vec3 original_position;
	bool _startAnimation = false;
	// bool _finishedAnimation = false;
private:
	std::weak_ptr<TowerController> _tower;
	glm::vec3 _offset;

	glm::vec3 _dir = { 0.f,0.f,0.f };
	bool _up = true;
	
	float _speed;
};