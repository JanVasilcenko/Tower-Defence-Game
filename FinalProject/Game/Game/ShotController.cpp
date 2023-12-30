#include "ShotController.h"
#include "Engine/ComponentFactory.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentPhysicsBody.h"
#include "Engine/MyEngine.h"
#include "MinionController.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/compatibility.hpp>

void ShotController::Init(rapidjson::Value& serializedData) {
	auto gameObject = GetGameObject().lock();

	if (!gameObject)
		return;

	auto parent = gameObject->GetParent().lock();
	if (!parent)
		return;

	_tower = parent->FindComponent<TowerController>();


	_offset = gameObject->DeserializeVector(serializedData["offset"]);
	_speed = serializedData["speed"].GetFloat();
	_damage = serializedData["damage"].GetInt();
	original_position = parent->GetPosition() + _offset;
	_moveBody = true;
	gameObject->SetScale(parent->GetScale());
	gameObject->SetPosition(original_position);

	auto bodyComponent = MyEngine::ComponentFactory::GetComponentOfType(serializedData["typeId"].GetString());
	gameObject->AddComponent(bodyComponent);
	bodyComponent->Init(serializedData["bodyData"]);

	_tower.lock()->currentShot = gameObject;
	if ((_tower.lock()->shotData) == nullptr) {
		 _tower.lock()->shotData = &serializedData;
	}

	if (auto wave = MyEngine::Engine::GetInstance()->GetGameObject("_EnemySpawner").lock()->FindComponent<WaveSpawnerComponent>().lock()) {
		_waveSpawner = wave;
	}
}


void ShotController::Update(float deltaTime) {

	if (_tower.lock()->IsInactive) {
		original_position = _tower.lock()->GetGameObject().lock()->GetPosition() + _offset;
		GetGameObject().lock()->SetPosition(original_position);
		return;
	}
	else if (_moveBody) {
		auto body = GetGameObject().lock()->FindComponent<ComponentPhysicsBody>().lock();
		body->setTransform(original_position, GetGameObject().lock()->GetEulerAngles().z);
		_moveBody = false;
	}

	if (_shoot) {
		targetName = _tower.lock()->_targetID;
		std::cout << "Message: The name of the target is " << targetName << std::endl;
		_startAiming = true;
		_initializeAim = true;
		_shoot = false;

	}
	if (_startAiming && !_collision) {
		auto& enemy = _waveSpawner.lock()->enemies[targetName];
		if (!enemy.lock())
			_collision = true;
		Aim(enemy.lock(), deltaTime);
	}

	if (_collision) {
		auto engine = MyEngine::Engine::GetInstance();
		auto parent = GetGameObject().lock()->GetParent().lock();
		engine->DestroyGameObject(this->GetGameObject().lock().get());
		parent->RemoveChild(this->GetGameObject().lock());
	}
}
void ShotController::Aim(std::shared_ptr<MyEngine::GameObject> enemy, float deltaTime) {
	
	auto shot = GetGameObject().lock();
	float rotation;
	
	if (!enemy) return;
	glm::vec2 currentPosition = glm::vec2(shot->GetPosition());
	glm::vec2 targetPosition = glm::vec2(enemy->GetPosition());
	glm::vec2 direction = glm::normalize(targetPosition-currentPosition);
	if (_initializeAim) {
		
		rotation = glm::atan(direction.y, direction.x) - glm::half_pi<float>();

		shot->SetEulerAngles(glm::vec3(0.f, 0.f, rotation));
		_initializeAim = false;
	}
	
	glm::vec2 velocity = direction*_speed;
	auto physics = shot->FindComponent<ComponentPhysicsBody>().lock();
	physics->setTransform(glm::vec2(currentPosition.x,currentPosition.y)+velocity, shot->GetEulerAngles().z);
	
}


void ShotController::OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) {
	if (!_collision && other->GetGameObject().lock()->GetName().find("Enemy") != std::string::npos) {
		auto enemy = other->GetGameObject().lock();
		auto controller = enemy->FindComponent<MinionController>().lock();
		controller->Die();
		auto itr = _waveSpawner.lock()->enemies.find(enemy->GetName());
		if (itr != _waveSpawner.lock()->enemies.end()) {
			_waveSpawner.lock()->enemies.erase(enemy->GetName());
		}

		_collision = true;
	}
	if (other->GetGameObject().lock()->GetName().find("shot") != std::string::npos) {

	}
 
}

void ShotController::OnCollisionEnd(ComponentPhysicsBody* other, b2Manifold* manifold) { 
	
} 

