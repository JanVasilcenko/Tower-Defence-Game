#include "TowerController.h"

#include "Engine/ComponentList.h"
#include "Engine/MyEngine.h"
#include "ComponentController.h"
#include "TowerComponent.h"
#include "ShotController.h"

void TowerController::Init(rapidjson::Value& serializedData) {
	_type = serializedData["type"].GetString();
	_range = serializedData["range"].GetFloat();
	_reloadTime = serializedData["reload time"].GetFloat();
	auto gameObject = GetGameObject().lock();
	gameObject->SetScale(glm::vec3(0.3));
	gameObject->SetEulerAngles(glm::vec3(0));
	gameObject->SetPosition(glm::vec3(0, 200, 0));

	CreateTestEnemy(); // FOR TESTING
}

void TowerController::Update(float deltaTime) {
	if (CheckForEnemies() && _canShoot) {
		Shoot(deltaTime);
	}
	if (_reload) {
		Reload(deltaTime);
	}
	if (destroyEnemy) {

		auto engine = MyEngine::Engine::GetInstance();
		// engine->DestroyAllGameObjects();
		
		auto s = _enemy->FindComponent<ComponentRendererSprite>().lock();
		s->SetSprite("towers", std::to_string(animation) + ".png");
		s->SetScale(s->GetSprite()->getScale() * 0.3f);
		animation++;
		if (animation > 61) {
			_enemy = nullptr;
			destroyEnemy = false;
			animation = 54;
		}
		
	}
	if(!destroyEnemy)
		UpdateEnemy(deltaTime);

	 std::cout << "Uses after: " << currentShot.use_count() << std::endl;
}

	
void TowerController::Shoot(float deltaTime) {
	for (auto& c : components) {
		c->FindComponent<TowerComponent>().lock()->_startAnimation = true;
	}
	
	if (currentShot != nullptr)
		currentShot->FindComponent<ShotController>().lock()->_shoot = true;

	_canShoot = false;
	_reload = true;
	// MyEngine::Engine::GetInstance()->DestroyGameObject(currentShot.get());
	
}
void TowerController::Reload(float deltaTime) {
	// Check that every component's animation is finished
	for (auto& c : components) {
		auto animation = c->FindComponent<TowerComponent>().lock()->_startAnimation;
		if (animation)
			return;
	}
	// Update the timer
	_timer += deltaTime;
	if (_timer >= _reloadTime) {
		_timer = 0.0f;
		_canShoot = true;
	}
	// ADD NEW SHOT

	/*auto engine = MyEngine::Engine::GetInstance();
	auto gameObject = GetGameObject().lock();
	auto new_shot = engine->CreateGameObject("shot" + std::to_string(shot_counter),gameObject).lock();*/

}

void TowerController::GenerateNewShot(glm::vec3 origin_pos) {
	shot_counter++;
	// MyEngine::Engine::GetInstance()->CreateGameObject(GetGameObject().lock()->GetName() + "_shot" + std::to_string(shot_counter));


}

void TowerController::CreateTestEnemy() {
	auto engine = MyEngine::Engine::GetInstance();
	auto parent = GetGameObject().lock();
	if (!parent)
		return;

	auto enemy = engine->CreateGameObject("Enemy", parent).lock();
	enemy->SetScale(parent->GetScale());
	enemy->SetPosition(glm::vec3(-250.f,350.f, 0.f));
	auto _renderer = enemy->CreateComponent<ComponentRendererSprite>().lock();
	_renderer->SetSprite("towers", "49.png");
	auto sprite = _renderer->GetSprite();
	sprite->setScale(enemy->GetScale());
	auto body = enemy->CreateComponent<ComponentPhysicsBody>().lock();
	glm::vec2 size = sprite->getSpriteSize();
	body->CreateBody(b2_kinematicBody, false, size *0.3f / 2.0f);
	body->setLinearVelocity(glm::vec2(1.f, 0.f));
	_enemy = enemy;
	 engine->DestroyGameObject(enemy.get());
	
}

void TowerController::UpdateEnemy(float deltaTime) {
	static float rotation = 0.0f;
	rotation += deltaTime * 50;
	
	if (_enemy == nullptr) {
		//CreateTestEnemy();
		return;
	}		

	_enemy->FindComponent<ComponentRendererSprite>().lock()->GetSprite()->setRotation(rotation);
	
	if (_enemy->GetPosition().x > 250) {
		auto engine = MyEngine::Engine::GetInstance();
		engine->DestroyGameObject(_enemy.get());
		CreateTestEnemy();
	}
}
bool TowerController::CheckForEnemies() {
	if (_enemy == nullptr) {
		return false;
	}
	return glm::distance(GetGameObject().lock()->GetPosition(), _enemy->GetPosition()) < _range;
}

