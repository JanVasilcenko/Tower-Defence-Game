#include "TowerComponent.h"
#include "TowerController.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/MyEngine.h"

void TowerComponent::Init(rapidjson::Value& serializedData) {

	auto gameObject = GetGameObject().lock();
	
	if (!gameObject)
		return;

	if(serializedData.HasMember("speed"))
		_speed = serializedData["speed"].GetFloat();

	auto parent = gameObject->GetParent().lock();
	if (!parent)
		return;
	
	// gameObject->SetName(parent->GetName() + "_" + gameObject->GetName());

	_offset = gameObject->DeserializeVector(serializedData["offset"]);
	original_position = parent->GetPosition() + _offset;
	
	//gameObject->SetScale(parent->GetScale());
	gameObject->SetScale(glm::vec3(0.3f, 0.3f, 0.3f));
	gameObject->SetPosition(original_position);
	
	_tower = parent->FindComponent<TowerController>();
	_tower.lock()->components.push_back(gameObject);
}

void TowerComponent::Update(float deltaTime) {

	if (GetGameObject().lock()->GetName().find("base") != std::string::npos) {

	
	// check parent tower controller is active

	if (auto tower = _tower.lock())
	{
		if (tower->IsInactive)
		{
			original_position = tower->GetGameObject().lock()->GetPosition() + _offset;
			GetGameObject().lock()->SetPosition(original_position);
		}
		else
		{
			int a = 0;
		}
	}

	if (GetGameObject().lock()->GetName() == "base") {

		_startAnimation = false;
	}
	if (_startAnimation) {
		ShootingAnimation(deltaTime);
	}
}
void TowerComponent::ShootingAnimation(float deltaTime) {
	auto gameObject = GetGameObject().lock();
	glm::vec3 targetPosition = original_position + glm::vec3(0, 20, 0);
	glm::vec3 currentPosition = gameObject->GetPosition();
	static float acceleration = 1.0f;
	
	if (_up) {
		_dir = { 0.f, 1.0, 0.f };
		if (glm::distance(currentPosition, targetPosition) < 0.5f) {
			_up = false;
			acceleration = 1.0f;
		}
	}

	if (!_up && glm::distance(original_position,currentPosition) < .5f) {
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
	
	gameObject->SetPosition(currentPosition + _dir* _speed*acceleration);
}
