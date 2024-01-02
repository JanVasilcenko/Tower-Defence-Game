#include "MinionController.h"

#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentPhysicsBody.h"
#include "Engine/MyEngine.h"
#include "Engine/EventManager.h"


/// <summary>
/// Initializes stats for minion, creating render component.
/// </summary>
/// <param name="minionType"> Type of minion to spawn</param>
/// <param name="minionHealth"> Health amount of minion</param>
/// <param name="minionSpeed"> Movement speed of minion</param>
/// <param name="coinsToDrop"> Amount of coins dropped by minion</param>
/// <param name="minionAttack"> Amount of health subtracted when minion passes</param>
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

/// <summary>
/// Determines a direction in which a minion should move to target and sets its linear velocity accodingly.
/// </summary>
/// <param name="target"> Target to move to</param>
/// <param name="deltaTime"> Time since last update</param>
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

/// <summary>
/// Sets a direction the minion is looking in and resets animation frames on change.
/// </summary>
/// <param name="direction"> Direction of looking</param>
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

/// <summary>
/// Increases a frame index to play animation and handles death.
/// </summary>
/// <param name="deltaTime"> Time since last update</param>
void MinionController::UpdateAnimation(float deltaTime) {
	if (isDead) {
		frameTimer += deltaTime;
		if (frameTimer >= frameTime) {
			frameTimer = 0.0f;
			currentFrame++;

			if (currentFrame >= 6) {
				DestroyMinion();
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

/// <summary>
/// Stops all movement by setting linear velocity to 0.
/// </summary>
void MinionController::StopMovement() {
	auto physics = physicsBody.lock();
	if (physics) {
		physics->setLinearVelocity(glm::vec2(0, 0));
	}
}


/// <summary>
/// Passing a minion, firing events to other components and destroying the minion. 
/// </summary>
void MinionController::MinionPassed() {
	EventManager::EventData eventData;
	EventManager& eventManager = EventManager::getInstance();
	eventData.coinsToDrop = 0;
	eventData.minionDamage = attack;
	eventManager.triggerEvent("MinionDied", eventData);
	eventManager.triggerEvent("MinionPassed", eventData);

	DestroyMinion();
}

/// <summary>
/// Sets waypoints the minion should follow.
/// </summary>
/// <param name="newWaypoints"> Vector of waypoints the minion should follow</param>
void MinionController::SetWaypoints(const std::vector<glm::dvec3>& newWaypoints) {
	waypoints = newWaypoints;
	currentWaypointIndex = 0;
	hasReachedFinalWaypoint = false;
}

/// <summary>
/// Stops the minion, sets a death animation and triggers events to notify other components.
/// </summary>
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

/// <summary>
/// Sets the correct death animation.
/// </summary>
/// <param name="frameNumber"> Frame number to set</param>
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

/// <summary>
/// Stops listener for event and destroys minion game object.
/// </summary>
void MinionController::DestroyMinion() {
	EventManager::getInstance().stopListening("GameOver", listenerID);
	auto engine = MyEngine::Engine::GetInstance();
	engine->DestroyGameObject(GetGameObject().lock().get());
}

/// <summary>
/// Deals damage to minion, triggering death if below 0.
/// </summary>
/// <param name="damage"> Damage to deal to the minion</param>
void MinionController::DealDamage(int damage) {
	hp -= damage;
	if (hp <= 0) Die();
}