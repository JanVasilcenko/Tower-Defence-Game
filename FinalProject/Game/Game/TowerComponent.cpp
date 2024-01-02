#include "TowerComponent.h"
#include "TowerController.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/MyEngine.h"

/// <summary>
/// Initialize Tower Components.
/// </summary>
/// <param name="serializedData"> Init data from the JSON scene</param>
void TowerComponent::Init(rapidjson::Value& serializedData) {

	auto gameObject = GetGameObject().lock();
	
	if (!gameObject)
		return;

	if(serializedData.HasMember("speed"))
		_speed = serializedData["speed"].GetFloat();

	auto parent = gameObject->GetParent().lock();
	if (!parent)
		return;

	_offset = gameObject->DeserializeVector(serializedData["offset"]);
	original_position = parent->GetPosition() + _offset;
	
	gameObject->SetScale(parent->GetScale());
	gameObject->SetPosition(original_position);
	
	_tower = parent->FindComponent<TowerController>();
	_tower.lock()->components.push_back(gameObject);
}

void TowerComponent::Update(float deltaTime) {

	// check parent tower controller is active

	if (auto tower = _tower.lock())
	{
		if (tower->IsInactive)
		{
			original_position = tower->GetGameObject().lock()->GetPosition() + _offset;
			
			GetGameObject().lock()->SetPosition(original_position);
		}
	}

	if (GetGameObject().lock()->GetName().find("base") != std::string::npos) {

		_startAnimation = false; // We do not want to animate the "base"-component.
	}
	if (_startAnimation) {
		ShootingAnimation(deltaTime);
	}
}
/// <summary>
/// Handles the animation performed when firing a shot.
/// </summary>
/// <param name="deltaTime"></param>
void TowerComponent::ShootingAnimation(float deltaTime) {
	auto gameObject = GetGameObject().lock();
	glm::vec3 targetPosition = original_position + glm::vec3(0, 15, 0);
	glm::vec3 currentPosition = gameObject->GetPosition();
	static float acceleration = 1.0f;

	if (_up) {
		_dir = { 0.f, 1.0, 0.f };
		if (targetPosition.y -currentPosition.y  < 0.5f) {
			_up = false;
			acceleration = 1.0f;
		}
	}
	if (!_up && currentPosition.y - original_position.y < .5f) {
		_dir = glm::vec3(0);
		_up = true;
		acceleration = 1.0f;
		_startAnimation = false;
		gameObject->SetPosition(original_position);
	}
	if (!_up) {
		acceleration += deltaTime;
		_dir = { 0.f, -0.2f, 0.f };
	}
	gameObject->SetPosition(currentPosition + _dir * _speed * acceleration);
}
