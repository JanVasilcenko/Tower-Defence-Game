#include "EnemyController.h"

#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentPhysicsBody.h"

void EnemyController::Init(rapidjson::Value& serializedData) {
	auto sharedSpriteRenderer = GetGameObject().lock()->CreateComponent<ComponentRendererSprite>().lock();
	spriteRenderer = sharedSpriteRenderer;
	spriteRenderer->SetSprite("enemy", "WalkDown_1.png");

	waypoints.push_back(glm::vec2(100, 500));
	waypoints.push_back(glm::vec2(400, 500));
	waypoints.push_back(glm::vec2(400, 100));
	waypoints.push_back(glm::vec2(100, 100));

	physicsBody = GetGameObject().lock()->FindComponent<ComponentPhysicsBody>();
}

void EnemyController::MoveTowards(const glm::vec2& target, float deltaTime) {
	auto physics = physicsBody.lock();

	if (!physics) return;

	glm::vec3 position3D = GetGameObject().lock()->GetPosition();
	glm::vec2 position(position3D.x, position3D.y);

	glm::vec2 direction = glm::normalize(target - position);
	glm::vec2 velocity = direction * speed;

	physics->setLinearVelocity(velocity);
}

void EnemyController::Update(float deltaTime) {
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
			return;
		}
		currentWaypointIndex++;
	}
}

void EnemyController::SetAnimation(Direction direction) {
	if (currentDirection != direction) {
		currentDirection = direction;
		currentFrame = 0;
	}
}

void EnemyController::UpdateAnimation(float deltaTime) {
	frameTimer += deltaTime;
	if (frameTimer >= frameTime) {
		frameTimer = 0.0f;
		currentFrame = (currentFrame + 1) % 6;

		std::string frameName;
		bool flip = false;
		switch (currentDirection) {
		case Direction::Up:
			frameName = "WalkUp_" + std::to_string(currentFrame + 1) + ".png";
			break;
		case Direction::Down:
			frameName = "WalkDown_" + std::to_string(currentFrame + 1) + ".png";
			break;
		case Direction::Left:
			frameName = "WalkLeft_" + std::to_string(currentFrame + 1) + ".png";
			break;
		case Direction::Right:
			frameName = "WalkLeft_" + std::to_string(currentFrame + 1) + ".png";
			flip = true;
			break;
		}

		spriteRenderer->SetSprite("enemy", frameName, flip);
	}
}

void EnemyController::StopMovement() {
	auto physics = physicsBody.lock();
	if (physics) {
		physics->setLinearVelocity(glm::vec2(0, 0));
	}
}

void EnemyController::SetWaypoints(const std::vector<glm::vec2>& newWaypoints) {
	waypoints = newWaypoints;
	currentWaypointIndex = 0;
	hasReachedFinalWaypoint = false;
}

void EnemyController::OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) {

}

void EnemyController::OnCollisionEnd(ComponentPhysicsBody* other, b2Manifold* manifold) {

}