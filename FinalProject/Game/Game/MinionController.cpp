#include "MinionController.h"

#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentPhysicsBody.h"
#include "Engine/MyEngine.h"
#include "Engine/EventManager.h"

void MinionController::SetupEnemy(std::string& enemyType, int health, float speed, int coinsToDrop, int minionAttack) {
	listenerID = EventManager::getInstance().startListening("GameOver", [this](const EventManager::EventData& data) {
		Die();
	});

	minionType = enemyType;
	this->speed = speed;
	this->hp = health;
	this->coinsToDrop = coinsToDrop;
	this->attack = minionAttack;

	auto gameObject = GetGameObject().lock();
	auto sharedSpriteRenderer = gameObject->CreateComponent<ComponentRendererSprite>().lock();
	spriteRenderer = sharedSpriteRenderer;
	spriteRenderer->SetSprite("enemy", minionType+"_WalkLeft_1.png");

	physicsBody = gameObject->FindComponent<ComponentPhysicsBody>();
}

void MinionController::MoveTowards(const glm::vec2& target, float deltaTime) {
	auto physics = physicsBody.lock();

	if (!physics || isDead) return;

	glm::vec3 position3D = GetGameObject().lock()->GetPosition();
	glm::vec2 position(position3D.x, position3D.y);

	glm::vec2 direction = glm::normalize(target - position);
	glm::vec2 velocity = direction * speed;

	physics->setLinearVelocity(velocity);
}

void MinionController::Update(float deltaTime) {
	if (waypoints.empty() || hasReachedFinalWaypoint) return; //Do not do anything if no path

	glm::vec2 currentTarget = waypoints[currentWaypointIndex];
	glm::vec3 position3D = GetGameObject().lock()->GetPosition();
	glm::vec2 position(position3D.x, position3D.y);

	glm::vec2 direction = currentTarget - position;
	if (glm::length(direction) > 0) {
		if (abs(direction.x) > abs(direction.y)) {
			SetAnimation(direction.x > 0 ? Direction::Right : Direction::Left);
		}
		else {
			SetAnimation(direction.y > 0 ? Direction::Up : Direction::Down);
		}
	}

	MoveTowards(currentTarget, deltaTime);
	UpdateAnimation(deltaTime);

	if (glm::distance(position, currentTarget) < 1.0f) {
		if (currentWaypointIndex == waypoints.size() - 1) {
			hasReachedFinalWaypoint = true;
			StopMovement();
			MinionPassed();
			return;
		}
		currentWaypointIndex++;
	}
}

void MinionController::SetAnimation(Direction direction) {
	if (currentDirection != direction) {
		currentDirection = direction;
		currentFrame = 0;
	}
}

//Test function that kills the enemy when space is pressed
void MinionController::KeyEvent(SDL_Event& event) {
	if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_SPACE)
		Die();
}

void MinionController::UpdateAnimation(float deltaTime) {
	if (isDead) {
		frameTimer += deltaTime;
		if (frameTimer >= frameTime) {
			frameTimer = 0.0f;
			currentFrame++;

			if (currentFrame >= 6) {
				EventManager::getInstance().stopListening("GameOver", listenerID);
				auto engine = MyEngine::Engine::GetInstance();
				engine->DestroyGameObject(GetGameObject().lock().get());
				return;
			}

			SetDeathAnimationFrame(currentFrame);
		}
		return;
	}

	frameTimer += deltaTime;
	if (frameTimer >= frameTime) {
		frameTimer = 0.0f;
		currentFrame = (currentFrame + 1) % 6;

		std::string frameName;
		bool flip = false;
		switch (currentDirection) {
		case Direction::Up:
			frameName = minionType +"_WalkUp_" + std::to_string(currentFrame + 1) + ".png";
			break;
		case Direction::Down:
			frameName = minionType+"_WalkDown_" + std::to_string(currentFrame + 1) + ".png";
			break;
		case Direction::Left:
			frameName = minionType+"_WalkLeft_" + std::to_string(currentFrame + 1) + ".png";
			break;
		case Direction::Right:
			frameName = minionType+"_WalkLeft_" + std::to_string(currentFrame + 1) + ".png";
			flip = true;
			break;
		}

		glm::vec3 position3D = GetGameObject().lock()->GetPosition();
		spriteRenderer->SetSprite("enemy", frameName, flip, 1);
	}
}

void MinionController::StopMovement() {
	auto physics = physicsBody.lock();
	if (physics) {
		physics->setLinearVelocity(glm::vec2(0, 0));
	}
}

void MinionController::MinionPassed() {
	EventManager::EventData eventData;
	EventManager& eventManager = EventManager::getInstance();
	eventData.coinsToDrop = coinsToDrop;
	eventData.minionDamage = attack;
	eventManager.triggerEvent("MinionDied", eventData);
	eventManager.triggerEvent("MinionPassed", eventData);

	EventManager::getInstance().stopListening("GameOver", listenerID);
	auto engine = MyEngine::Engine::GetInstance();
	engine->DestroyGameObject(GetGameObject().lock().get());
}

void MinionController::SetWaypoints(const std::vector<glm::dvec3>& newWaypoints) {
	waypoints = newWaypoints;
	currentWaypointIndex = 0;
	hasReachedFinalWaypoint = false;
}

void MinionController::Die() {
	isDead = true;
	StopMovement();
	currentFrame = 0;
	frameTimer = 0.0f;

	EventManager::EventData eventData;
	EventManager& eventManager = EventManager::getInstance();
	eventData.coinsToDrop = coinsToDrop;
	eventManager.triggerEvent("MinionDied", eventData);

	SetDeathAnimationFrame(currentFrame);
}

void MinionController::SetDeathAnimationFrame(int frameNumber) {
	std::string frameName = minionType;
	bool flip = false;
	switch (currentDirection) {
	case Direction::Up:
		frameName += "_DeathUp_" + std::to_string(frameNumber + 1) + ".png";
		break;
	case Direction::Down:
		frameName += "_DeathDown_" + std::to_string(frameNumber + 1) + ".png";
		break;
	case Direction::Left:
		frameName += "_DeathLeft_" + std::to_string(frameNumber + 1) + ".png";
		break;
	case Direction::Right:
		frameName += "_DeathLeft_" + std::to_string(frameNumber + 1) + ".png";
		flip = true;
		break;
	}

	spriteRenderer->SetSprite("enemy", frameName, flip, 1);
}

void MinionController::OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) {
	if (isDead) return;

	//TODO detection of projectile and subtract hp

	//TODO detection of end of the road -> player loses points
}