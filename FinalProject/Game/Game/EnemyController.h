#pragma once

#include "Engine/Component.h"
#include "Engine/Components/ComponentRendererSprite.h"

class EnemyController : public MyEngine::Component {
private:
	std::weak_ptr<ComponentPhysicsBody> physicsBody;
	std::vector<glm::vec2> waypoints;
	int currentWaypointIndex = 0;
	float speed = 1.0f;
	bool hasReachedFinalWaypoint = false;
	std::shared_ptr<ComponentRendererSprite> spriteRenderer;

	enum class Direction {
		Up,
		Down,
		Left,
		Right
	};

	Direction currentDirection = Direction::Down;
	int currentFrame = 0;
	float frameTime = 0.1f;
	float frameTimer = 0.0f;


public:
	virtual void Init(rapidjson::Value& serializedData) override;
	virtual void Update(float) override;
	void MoveTowards(const glm::vec2& target, float deltaTime);
	void SetAnimation(Direction direction);
	void UpdateAnimation(float deltaTime);
	void StopMovement();
	void SetWaypoints(const std::vector<glm::vec2>& newWaypoints);
	void OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) override;
	void OnCollisionEnd(ComponentPhysicsBody* other, b2Manifold* manifold) override;
};