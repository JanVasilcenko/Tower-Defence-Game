#include "TowerController.h"

#include "Engine/ComponentList.h"
#include "Engine/MyEngine.h"
#include "WaveSpawnerComponent.h"
#include "TowerComponent.h"
#include "ShotController.h"
#include "Engine/EventManager.h"
/// <summary>
/// Initialize the Tower.
/// </summary>
/// <param name="serializedData"> Init data from the JSON scene</param>
void TowerController::Init(rapidjson::Value& serializedData) {

	EventManager& eventManager = EventManager::getInstance();
	listenerID = EventManager::getInstance().startListening("GameOver", [this](const EventManager::EventData& data) {
		DestroyTower(); // Subscribe to the Game Over event
		});

	_type = serializedData["type"].GetString();
	_range = serializedData["range"].GetFloat();
	_reloadTime = serializedData["reload time"].GetFloat();
	auto scale = serializedData["scale"].GetFloat();
	auto gameObject = GetGameObject().lock();
	gameObject->ResetTransform();
	gameObject->SetScale(glm::vec3(scale));
	gameObject->SetEulerAngles(glm::vec3(1));
	gameObject->SetPosition(glm::vec3(1));

	waveSpawner = MyEngine::Engine::GetInstance()->GetGameObject("_EnemySpawner");
}

void TowerController::Update(float deltaTime) {
	if (IsInactive) return; // Do nothing while inactive

	if (_canShoot && CheckForEnemies()) {
		SetTarget();
		Shoot(deltaTime);
		currentShot = nullptr;
	}
	if (_reload) {
		Reload(deltaTime);
	}
}

/// <summary>
/// Sends a shooting signal to all the tower components.
/// </summary>
/// <param name="deltaTime"></param>
void TowerController::Shoot(float deltaTime) {
	for (auto& c : components) {
		c->FindComponent<TowerComponent>().lock()->_startAnimation = true;
	}
	
	if (currentShot != nullptr)
		currentShot->FindComponent<ShotController>().lock()->_shoot = true;

	_canShoot = false;
	_reload = true;
}
/// <summary>
/// Calls "GenerateShot" and checks if the tower components are back in their reload positions.
/// </summary>
/// <param name="deltaTime"></param>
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
/// <summary>
/// Creates a new shot GameObject.
/// For future implementations we would have more types of towers
/// and thus would need to base the sprites on the respective types.
/// </summary>
void TowerController::GenerateNewShot() {
	shot_counter++;
	auto gameObject = GetGameObject().lock();
	auto new_shot = MyEngine::Engine::GetInstance()->CreateGameObject(gameObject->GetName() + "_shot" + std::to_string(shot_counter), gameObject).lock();
	auto renderer = new_shot->CreateComponent<ComponentRendererSprite>().lock();
	renderer->SetSprite("towers", "35.png", true, 150);
	auto controller = new_shot->CreateComponent<ShotController>().lock();
	controller->Init(*this->shotData);
}

/// <summary>
/// Returns true if any enemies are within the Tower range.
/// </summary>
/// <returns></returns>
bool TowerController::CheckForEnemies() {
	auto gameObject = GetGameObject().lock();
	if (!gameObject) return false;
	auto waveController = waveSpawner.lock()->FindComponent<WaveSpawnerComponent>().lock();
	for (auto& e : waveController->enemies)
	{
		if (e.second.lock() != nullptr)
			if (glm::distance(gameObject->GetPosition(), e.second.lock()->GetPosition()) < _range)
				return true;
	}
	return false;
}
/// <summary>
/// Gets the closest enemy within ranges and parses its name to _targetID.
/// </summary>
void TowerController::SetTarget() {
	
	auto waveController = waveSpawner.lock()->FindComponent<WaveSpawnerComponent>().lock();

	auto garbage = waveController->enemies.begin();
	while (garbage != waveController->enemies.end()) {
		if (garbage->second.lock() == nullptr) {
			waveController->enemies.erase(garbage++);
		}
		else {
			garbage++;
		}
	}

	if (waveController->enemies.size() <= 1) {
		auto it = waveController->enemies.begin();
	}
	auto it = std::min_element(std::begin(waveController->enemies), std::end(waveController->enemies),
		[&](std::pair<std::string, std::weak_ptr<MyEngine::GameObject>> a,
			std::pair<std::string, std::weak_ptr<MyEngine::GameObject>> b)
		{
			return ((a.second.lock() != nullptr && b.second.lock() != nullptr) && 
				glm::distance(a.second.lock()->GetPosition(), GetGameObject().lock()->GetPosition())
				< glm::distance(b.second.lock()->GetPosition(), GetGameObject().lock()->GetPosition())
			);
		});

	if (it->second.lock() != nullptr) {
		_targetID = it->first;
	}
}
/// <summary>
/// Flags the tower GameObject for deletion and takes care of clearing its child objects.
/// </summary>
void TowerController::DestroyTower() {
	EventManager::getInstance().stopListening("GameOver", listenerID);

	// change tile body data back to "canBuild" so that tiles are not blocked when the game gets restarted
	void* vp = static_cast<void*>(new std::string("canBuild"));
	_tileBody->SetUserData(vp);

	auto engine = MyEngine::Engine::GetInstance();
	auto gameObject = GetGameObject().lock();
	this->IsInactive = true;
	for (auto& c : components) {
		engine->DestroyGameObject(c.get());
		gameObject->RemoveChild(c);
	}
	currentShot = nullptr;
	this->components.clear();
	auto waveComponent = waveSpawner.lock()->FindComponent<WaveSpawnerComponent>().lock();
	waveComponent->enemies.clear();
	engine->DestroyGameObject(GetGameObject().lock().get());
}


