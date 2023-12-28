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
	if (!_tower.lock()->shotData.IsObject()) {
		_tower.lock()->shotData = serializedData;
	}
}

void ShotController::Update(float deltaTime) {
	bool startAiming = false;
	if (_shoot) {
		
		// enemy = std::make_shared<MyEngine::GameObject>(_tower.lock()->_target);
		startAiming = true;

	}
	if(startAiming)
		Aim(enemy);
	if (_collision) {
		
		auto engine = MyEngine::Engine::GetInstance();
		auto parent = GetGameObject().lock()->GetParent().lock();
		engine->DestroyGameObject(this->GetGameObject().lock().get());
		parent->RemoveChild(this->GetGameObject());
		engine->DestroyGameObject(enemy.get());
		parent->RemoveChild(enemy);
	}
}
void ShotController::Aim(std::weak_ptr<MyEngine::GameObject> enemy) {
	auto shot = GetGameObject().lock();
	auto target = enemy.lock();
	if (!target) return;


	glm::vec2 currentPosition = glm::vec2(shot->GetPosition());
	glm::vec2 targetPosition = glm::vec2(target->GetPosition());
	glm::vec2 direction = glm::normalize(targetPosition-glm::vec2(original_position));
	glm::vec2 forward = glm::normalize(currentPosition);

	float angle = glm::acos(glm::dot(forward, direction));
	float rotation = angle+M_PI;
	std::cout << rotation << std::endl;
	glm::vec2 velocity = direction*1.f;
	auto physics = shot->FindComponent<ComponentPhysicsBody>().lock();
	physics->setTransform(glm::vec2(currentPosition.x,currentPosition.y)+velocity, rotation);
}

void ShotController::OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) {
	if (other->GetGameObject().lock()->GetName().find("Enemy") != std::string::npos) {
		enemy = other->GetGameObject().lock();
		
		_collision = true;
	}
 
}

void ShotController::OnCollisionEnd(ComponentPhysicsBody* other, b2Manifold* manifold) { 
	
} 

