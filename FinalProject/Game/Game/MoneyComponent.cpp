#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/EventManager.h"
#include "Engine/Components/ComponentPhysicsBody.h"
#include "MoneyComponent.h"

#include "BuilderGUI.h"

#include "SDL.h"

#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtx/matrix_decompose.hpp"
#include "glm/gtx/transform.hpp"
#include "SDL.h"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/euler_angles.hpp"
#include "glm/gtx/transform.hpp"


namespace MyEngine {

	void MoneyComponent::Init(rapidjson::Value& serializedData) {

		m_balance = serializedData["balance"].GetInt();

		EventManager& eventManager = EventManager::getInstance();

		eventManager.startListening("MinionDied", [this](const EventManager::EventData& data) {
			MoneyComponent::AddCoins(data.coinsToDrop);
			});

		eventManager.startListening("BuyRequest", [this](const EventManager::EventData& data) {
			MoneyComponent::TryBuy(data.price);
			});

	}

	void MoneyComponent::TryBuy(int price)
	{
		if (m_balance >= price)
		{
			m_balance -= price;

			EventManager::EventData eventData;
			EventManager& eventManager = EventManager::getInstance();
			eventManager.triggerEvent("BuySuccess", eventData);
		}
	}


	void MoneyComponent::AddCoins(int increase)
	{
		m_balance += increase;
	}
}