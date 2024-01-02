#include "ShotController.h"
#include "Engine/ComponentFactory.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentPhysicsBody.h"
#include "Engine/MyEngine.h"
#include "MinionController.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/compatibility.hpp>
/// <summary>
/// Initialize shots.
/// </summary>
/// <param name="serializedData"> Init data from the JSON scene </param>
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
	// Initial placement when tower is placed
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
	// After placement updates
	if (_shoot) {
		targetName = _tower.lock()->_targetID;
		_startAiming = true;
		_initializeAim = true;
		_shoot = false;
	}

	if (_startAiming && !_collision) {
		auto& enemy = _waveSpawner.lock()->enemies[targetName];
		if (!enemy.lock())
			_collision = true; // Destroy the shot if the target is no longer there
		Aim(enemy.lock(), deltaTime);
	}

	if (_collision) {
		auto engine = MyEngine::Engine::GetInstance();
		auto parent = GetGameObject().lock()->GetParent().lock();
		engine->DestroyGameObject(this->GetGameObject().lock().get());
		parent->RemoveChild(this->GetGameObject().lock());
	}
}

/// <summary>
/// Rotates and moves the shot in the direction of a target enemy.
/// </summary>
/// <param name="enemy"></param>
/// <param name="deltaTime"></param>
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

/// <summary>
/// Upon detecting a collision with an enemy, the shot gets deleted and damage is dealt to the target.
/// We encountered no issues with shots colliding with each other, but this case should still be dealt
/// with going forward. For now, it is not included in the actual code.
/// </summary>
/// <param name="other"></param>
/// <param name="manifold"></param>
void ShotController::OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) {
	if (!_collision && other->GetGameObject().lock()->GetName().find("Enemy") != std::string::npos) {
		auto enemy = other->GetGameObject().lock();
		auto controller = enemy->FindComponent<MinionController>().lock();
		controller->DealDamage(_damage);
		if (controller->isDead) {
			auto itr = _waveSpawner.lock()->enemies.find(enemy->GetName());
			if (itr != _waveSpawner.lock()->enemies.end()) {
				_waveSpawner.lock()->enemies.erase(enemy->GetName());
			}
		}
		
		_collision = true;
	}
}


