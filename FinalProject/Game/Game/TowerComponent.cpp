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
	
	gameObject->SetScale(parent->GetScale());
	//gameObject->SetScale(glm::vec3(0.3f, 0.3f, 0.3f));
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
		else
		{
			 
			int a = 0; 
		}
	}

	if (GetGameObject().lock()->GetName().find("base") != std::string::npos) {

		_startAnimation = false;
	
	}
	else {
		auto Y = GetGameObject().lock()->GetPosition().y;
			if (Y > original_position.y + glm::vec3(0, 20, 0).y) {
				std::cout << "Name: " << GetGameObject().lock()->GetName() << " | Position: " << GetGameObject().lock()->GetPosition().y 
					<< " | _up: " << _up << " | startAnimation: " << _startAnimation <<std::endl;
				
		}
		
	}

	if (_startAnimation) {
		ShootingAnimation(deltaTime);
	}
}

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
