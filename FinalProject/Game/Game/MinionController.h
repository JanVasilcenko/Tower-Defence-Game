#pragma once

#include "Engine/Component.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/EventManager.h"

class MinionController : public MyEngine::Component {


private:
	//Animation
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
	bool isDead = false;

	//Navigation
	std::vector<glm::dvec3> waypoints;
	int currentWaypointIndex = 0;
	bool hasReachedFinalWaypoint = false;

	//Dependencies
	std::weak_ptr<ComponentPhysicsBody> physicsBody;
	std::shared_ptr<ComponentRendererSprite> spriteRenderer;

	//Minion stats
	float speed = 0.8f;
	int hp = 1;
	std::string minionType;
	int coinsToDrop = 0;
	int attack = 1;

	//Events
	EventManager::ListenerID listenerID;

public:
	virtual void Update(float) override;
	void SetupEnemy(std::string& enemyType, int health, float speed, int coinsToDrop, int minionAttack);
	void MoveTowards(const glm::vec2& target, float deltaTime);
	void SetAnimation(Direction direction);
	void UpdateAnimation(float deltaTime);
	void StopMovement();
	void MinionPassed();
	void SetWaypoints(const std::vector<glm::dvec3>& newWaypoints);
	void OnCollisionStart(ComponentPhysicsBody* other, b2Manifold* manifold) override;
	void SetDeathAnimationFrame(int frameNumber);
	void KeyEvent(SDL_Event& event);
	void Die();
	void DestroyMinion();
};