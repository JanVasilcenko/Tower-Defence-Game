#include "TowerController.h"

#include "Engine/ComponentList.h"
#include "Engine/MyEngine.h"
#include "ComponentController.h"

void TowerController::Init(rapidjson::Value& serializedData) {
	
	_atlas = serializedData["atlas"].GetString();
	_sprites = DeserializeArray(serializedData["sprites"]);
	_names = DeserializeArray(serializedData["names"]);
	_offsets = DeserializeOffsets(serializedData["offsets"]);
	GenerateTowerComponents(_atlas, _sprites, _names, _offsets);
	TestEnemy();
}

void TowerController::Update(float deltaTime) {
	Shooting(deltaTime);
	if (destroyEnemy) {
		_enemy->FindComponent<ComponentRendererSprite>().lock()->SetSprite(_atlas, std::to_string(animation) + ".png");
		animation++;
		if (animation > 61) {
			_enemy = nullptr;
			
			destroyEnemy = false;
			animation = 54;
		}
	}
}


/// <summary>
/// This method creates a tower model based on the serialized data from the scene file.
/// </summary>
/// <param name="atlas"> Atlas data </param>
/// <param name="sprites"> Tower structure sprites </param>
/// <param name="names"> Names of the tower structures </param>
/// <param name="offsets"> Offsets used for structure placement </param>
void TowerController::GenerateTowerComponents(std::string atlas, std::vector<std::string> sprites, std::vector<std::string> names, std::vector<glm::vec3> offsets) {
	auto engine = MyEngine::Engine::GetInstance();
	auto parent = GetGameObject().lock();
	if (!parent)
		return;
	float scale = 0.3f;

	for (int i = 0; i < sprites.size(); i++) {
		auto _tComp = engine->CreateGameObject(names[i], parent).lock();
		_tComp->SetScale(parent->GetScale()*scale);
		_tComp->SetPosition(parent->GetPosition() + offsets[i]);
		auto _renderer = _tComp->CreateComponent<ComponentRendererSprite>().lock();
		_renderer->SetSprite(atlas, sprites[i]);
		auto sprite = _renderer->GetSprite();
		auto body = _tComp->CreateComponent<ComponentPhysicsBody>().lock();
		glm::vec2 size = sprite->getSpriteSize();
		if (_tComp->GetName() == "base") {
			body->CreateBody(b2_staticBody, true, size * scale / 2.0f);
		}
		else if (_tComp->GetName() == "shot0") {
			body->CreateBody(b2_dynamicBody, false, size * scale / 2.0f);
			body->setGravityScale(0.0f);
		}
		else {
			body->CreateBody(b2_kinematicBody, true, size * scale / 2.0f);
			
		}
		if (_tComp->GetName() != "shot0") {
			components.push_back(_tComp);
		}
		else {
			auto CC = _tComp->CreateComponent<ComponentController>().lock();
			sprite->setRotation(180.f);
			shots.push_back(_tComp);
			engine->DestroyGameObject(_tComp.get());
		}
	}
}

/// <summary>
/// Converts a rapidjson GenericArray into easily iteratable string vector
/// </summary>
/// <param name="arrayData"> The string data to be converted </param>
/// <returns> A std::vector containing generic strings </returns>
std::vector<std::string> TowerController::DeserializeArray(rapidjson::Value& arrayData) {
	assert(arrayData.IsArray() && "Trying to deserialize a vector from non-vector json value");

	std::vector<std::string> ret;
	for (int i = 0; i < arrayData.Size(); ++i)
		ret.push_back(arrayData[i].GetString());

	return ret;
}
std::vector<glm::vec3> TowerController::DeserializeOffsets(rapidjson::Value& arrayData) {
	assert(arrayData.IsArray() && "Trying to deserialize a vector from non-vector json value");

	std::vector<glm::vec3> ret;
	for (int i = 0; i < arrayData.Size(); ++i)
		ret.push_back(glm::vec3(
			arrayData[i][0].GetFloat(),
			arrayData[i][1].GetFloat(),
			arrayData[i][2].GetFloat())
		);

	return ret;
}
	
void TowerController::Shooting(float deltaTime) {
	auto parent = GetGameObject().lock();
	auto engine = MyEngine::Engine::GetInstance();

	

	if (!parent)
		return;
	
	std::shared_ptr<MyEngine::GameObject> _front;
	std::shared_ptr<MyEngine::GameObject> _back;

	glm::vec3 frontOriginalPos = parent->GetPosition() + _offsets[1];
	glm::vec3 backOriginalPos = parent->GetPosition() + _offsets[2];
	glm::vec3 shotOriginalPos = parent->GetPosition() + _offsets[3];

	static float timeSinceLastShot = 0.0f;
	const float shootInterval = 2.0f; 

	for (auto& child : components) {
		if (child->GetName() == "front") {
			_front = child;
		}
		else if (child->GetName() == "back") {
			_back = child;
		}
	}
	// Update the timer
	timeSinceLastShot += deltaTime;
	
	if (_front->GetPosition().y >= frontOriginalPos.y + 20.0f && _back->GetPosition().y >= backOriginalPos.y + 20.0f) {

		t_move = glm::vec2(0.f, -0.8f);
	}

	if (timeSinceLastShot >= shootInterval) {
		
		if (_front->GetPosition().y <= frontOriginalPos.y && _back->GetPosition().y <= backOriginalPos.y) {
			t_move = glm::vec2(0.f, 0.8f);

		}
		if (components.size() < 4) {
			TestEnemy();
		}
		for (auto& shot : shots) {
			if (shot != nullptr) {
				if (shotOriginalPos.y + 150.f > shot->GetPosition().y && shot->GetPosition().y >= shotOriginalPos.y) {
					s_move = glm::vec2(0.f, 1.5f);
					shot->FindComponent<ComponentPhysicsBody>().lock()->setLinearVelocity(s_move);
				}
			}
		}

		if (_front->GetPosition().y == frontOriginalPos.y && _back->GetPosition().y == backOriginalPos.y) {
			if (_front->FindComponent<ComponentPhysicsBody>().lock()->getLinearVelocity().y != 0.f) {
				// Reset the timer
				timeSinceLastShot = 0.0f;
				t_move = glm::vec2(0.f, 0.f);
				GenerateNewShot(shotOriginalPos);
			}
		}
	}

	for (auto& shot : shots) {
		if (shot != nullptr) {
			if (shotOriginalPos.y + 200.f <= shot->GetPosition().y ) {
				shots.erase(std::remove(shots.begin(), shots.end(), shot), shots.end());
				engine->DestroyGameObject(shot.get());
			}
			if (shot->FindComponent<ComponentController>().lock()->collision) {
				shots.erase(std::remove(shots.begin(), shots.end(), shot), shots.end());
				engine->DestroyGameObject(shot.get());
				destroyEnemy = true;
			}
		}
	}
	
	_front->FindComponent<ComponentPhysicsBody>().lock()->setLinearVelocity(t_move);
	_back->FindComponent<ComponentPhysicsBody>().lock()->setLinearVelocity(t_move);
}

void TowerController::GenerateNewShot(glm::vec3 origin_pos) {
	shot_counter++;
	auto engine = MyEngine::Engine::GetInstance();
	auto parent = GetGameObject().lock();
	if (!parent)
		return;

	auto new_shot = engine->CreateGameObject("shot" + std::to_string(shot_counter), parent).lock();
	new_shot->SetScale(parent->GetScale() * 0.3f);
	new_shot->SetPosition(origin_pos);
	auto _renderer = new_shot->CreateComponent<ComponentRendererSprite>().lock();
	_renderer->SetSprite(_atlas, _sprites[3]);
	auto sprite = _renderer->GetSprite();
	glm::vec2 size = sprite->getSpriteSize();
	auto body = new_shot->CreateComponent<ComponentPhysicsBody>().lock();
	body->CreateBody(b2_dynamicBody, false, size * 0.3f / 2.0f);
	body->setGravityScale(0.0f);
	auto CC = new_shot->CreateComponent<ComponentController>().lock();
	sprite->setRotation(180.f);
	shots.push_back(new_shot);
	
}
void TowerController::TestEnemy() {
	auto engine = MyEngine::Engine::GetInstance();
	auto parent = GetGameObject().lock();
	if (!parent)
		return;

	auto enemy = engine->CreateGameObject("Enemy", parent).lock();
	enemy->SetScale(parent->GetScale()*0.3f);
	enemy->SetPosition(parent->GetPosition() + glm::vec3(0.f,150.f, 0.f));
	auto _renderer = enemy->CreateComponent<ComponentRendererSprite>().lock();
	_renderer->SetSprite("towers", "49.png");
	auto sprite = _renderer->GetSprite();
	auto body = enemy->CreateComponent<ComponentPhysicsBody>().lock();
	glm::vec2 size = sprite->getSpriteSize();
	body->CreateBody(b2_kinematicBody, false, size *0.3f / 2.0f);

	_enemy = enemy;
	engine->DestroyGameObject(enemy.get());
}
