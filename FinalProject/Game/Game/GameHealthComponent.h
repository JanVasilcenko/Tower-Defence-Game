#pragma once

#include "Engine/Component.h"

class GameHealthComponent : public MyEngine::Component {
public:
	void Init(rapidjson::Value& serializedData) override;
	void RenderGUI() override;
	void MinionPassed(int damage);

private:
	int maxHealth;
	int health;
	bool gameOver;
};