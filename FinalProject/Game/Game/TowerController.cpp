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
}

void TowerController::Update(float deltaTime) {

	if (_canShoot && CheckForEnemies() ) {

		SetTarget();


	if (IsInactive) return;

	if (CheckForEnemies() && _canShoot) {

		Shoot(deltaTime);
		currentShot = nullptr;
		_target = nullptr;
		
	}
	if (_reload) {
		Reload(deltaTime);
	}
	
	
	if(!destroyEnemy)
		UpdateEnemy(deltaTime);
}

	
void TowerController::Shoot(float deltaTime) {
	for (auto& c : components) {
		c->FindComponent<TowerComponent>().lock()->_startAnimation = true;
	}
	
	if (currentShot != nullptr)
		currentShot->FindComponent<ShotController>().lock()->_shoot = true;

	_canShoot = false;
	_reload = true;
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
		GenerateNewShot();
		_reload = false;
		_canShoot = true;
	}

}

void TowerController::GenerateNewShot() {
	shot_counter++;
	auto gameObject = GetGameObject().lock();
	auto new_shot = MyEngine::Engine::GetInstance()->CreateGameObject(gameObject->GetName() + "_shot" + std::to_string(shot_counter), gameObject).lock();
	auto renderer = new_shot->CreateComponent<ComponentRendererSprite>().lock();
	
	renderer->SetSprite("towers", "35.png");
	auto controller = new_shot->CreateComponent<ShotController>().lock();
	controller->Init(this->shotData);
}

void TowerController::CreateTestEnemy() {
	static int count = 0.0f;
	auto engine = MyEngine::Engine::GetInstance();
	auto parent = GetGameObject().lock();
	if (!parent)
		return;
	for (int i = 0; i < 8; ++i) {
		auto enemy = engine->CreateGameObject("Enemy" + std::to_string(count), parent).lock();
		enemy->SetScale(parent->GetScale());
		enemy->SetPosition(glm::vec3((i*80)-250.f, 400.f, 0.f));
		auto _renderer = enemy->CreateComponent<ComponentRendererSprite>().lock();
		_renderer->SetSprite("towers", "49.png");
		glm::vec2 size = _renderer->GetSprite()->getSpriteSize();
		auto body = enemy->CreateComponent<ComponentPhysicsBody>().lock();
		body->CreateBody(b2_kinematicBody, false, size * 0.3f / 2.0f);
		/*body->setLinearVelocity(glm::vec2(-1.f, 0.f));
		body->setAngularVelocity(1);*/
		testEnemies.push_back(enemy);
		// engine->DestroyGameObject(enemy.get());
		count++;
	}
	
	
}

void TowerController::UpdateEnemy(float deltaTime) {

	//static float timer = 0.0f;
	//timer += deltaTime;

	//
	//if (_enemy == nullptr && timer > 4.f) {
	//	timer = 0.0f;
	//	CreateTestEnemy();
	//}
	//if (_enemy == nullptr)
	//	return;
	//
	//if (_enemy->GetPosition().x > 250) {
	//	auto engine = MyEngine::Engine::GetInstance();
	//	engine->DestroyGameObject(_enemy.get());
	//	CreateTestEnemy();
	//}
}
bool TowerController::CheckForEnemies() {
	auto gameObject = GetGameObject().lock();
	if (!gameObject) return false;

	for (auto& e : testEnemies)
	{
		if (e.lock() != nullptr)
			if (glm::distance(gameObject->GetPosition(), e.lock()->GetPosition()) < _range * 2) 
				return true;
	}
	return false;
}

void TowerController::SetTarget() {
	auto it = std::min_element(std::begin(testEnemies), std::end(testEnemies),
		[&](std::weak_ptr<MyEngine::GameObject> a, std::weak_ptr<MyEngine::GameObject> b)
		{
			return glm::distance(a.lock()->GetPosition(), GetGameObject().lock()->GetPosition())
				< glm::distance(b.lock()->GetPosition(), GetGameObject().lock()->GetPosition());
		});
	std::cout << it->lock()->GetName() << std::endl;
	_target = it->lock();
	testEnemies.erase(it);
}


