#pragma once
#pragma once
#include "Engine/Component.h"

class MoneyComponent : public MyEngine::Component {
public:
	void Init(rapidjson::Value& serializedData) override;
	void TryBuy(int price);
	void RenderGUI() override;

private:
	int _balance = 0;
	void AddCoins(int increase);

	EventManager::ListenerID listenerID;
};
