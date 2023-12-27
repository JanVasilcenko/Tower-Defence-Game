#include "ShotController.h"
#include "Engine/ComponentFactory.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentPhysicsBody.h"
#include "Engine/MyEngine.h"


void ShotController::Init(rapidjson::Value& serializedData) {
	auto gameObject = GetGameObject().lock();

	if (!gameObject)
		return;

	auto parent = gameObject->GetParent().lock();
	if (!parent)
		return;
	// Set the first shot name to avoid duplictate names
	gameObject->SetName(parent->GetName() + "_shot");
	
	auto offset = gameObject->DeserializeVector(serializedData["offset"]);
	_speed = serializedData["speed"].GetFloat();
	original_position = parent->GetPosition() + offset;	

	gameObject->SetScale(parent->GetScale());
	if (serializedData.HasMember("rotation")) {
		auto f = serializedData["rotation"].GetFloat();
		gameObject->SetEulerAngles(glm::vec3(0.f, 0.f, f));

	}
	gameObject->SetPosition(original_position);

	auto body = MyEngine::ComponentFactory::GetComponentOfType(serializedData["typeId"].GetString());
	gameObject->AddComponent(body);
	body->Init(serializedData["bodyData"]);
	_tower = parent->FindComponent<TowerController>();
	_tower.lock()->currentShot = gameObject;
	//_tower.lock()->shotData = serializedData;
}

void ShotController::Update(float deltaTime) {


	if (_shoot) {
		Aim(_tower.lock()->_enemy);
	}

	if (_collision) {
		
	}
	
	// std::cout << "Uses IN SC: " << GetGameObject().use_count() << std::endl;
}
void ShotController::Aim(std::weak_ptr<MyEngine::GameObject> enemy) {
	auto shot = GetGameObject();

	glm::vec3 currentPosition = shot.lock()->GetPosition();
	glm::vec3 targetPosition = enemy.lock()->GetPosition();

	glm::vec2 direction = glm::normalize(targetPosition - currentPosition);
	glm::vec2 velocity = direction * _speed;

	shot.lock()->FindComponent<ComponentPhysicsBody>().lock()->setLinearVelocity(velocity);
}

void ShotController::OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) {
	if (other->GetGameObject().lock()->GetName() == "Enemy") {
		_tower.lock()->destroyEnemy = true;
		_tower.lock() = nullptr;
		_shoot = false;
		_collision = true;
	} 
}

void ShotController::OnCollisionEnd(ComponentPhysicsBody* other, b2Manifold* manifold) { 
	
} 

