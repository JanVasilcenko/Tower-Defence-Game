#pragma once

#include "Engine/Component.h"
#include "Engine/MyEngine.h"

class GameHealthComponent : public MyEngine::Component {
public:
	void Init(rapidjson::Value& serializedData) override;
	void RenderGUI() override;
	void MinionPassed(int damage);
	void KeyEvent(SDL_Event& event);

private:
	int maxHealth;
	int health;
	bool gameOver;
};