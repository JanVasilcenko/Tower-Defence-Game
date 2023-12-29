#pragma once
#pragma once
#include "Engine/Component.h"

namespace MyEngine {

	class MoneyComponent : public MyEngine::Component {
	public:
		void Init(rapidjson::Value& serializedData) override;
		void TryBuy(int price);

	private:
		int m_balance = 0;
		void AddCoins(int increase);

		EventManager::ListenerID listenerID;
	};
}