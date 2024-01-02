#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/EventManager.h"
#include "MoneyComponent.h"

void MoneyComponent::Init(rapidjson::Value& serializedData) {

	_balance = serializedData["balance"].GetInt();

	EventManager& eventManager = EventManager::getInstance();

	eventManager.startListening("MinionDied", [this](const EventManager::EventData& data) {
		MoneyComponent::AddCoins(data.coinsToDrop);
		});

	eventManager.startListening("BuyRequest", [this](const EventManager::EventData& data) {
		MoneyComponent::TryBuy(data.price);
		});

	eventManager.startListening("ResetGame", [this](const EventManager::EventData& data) {
		_balance = 200;
		});
}

/// <summary>
/// Triggers BuySuccess if the player can buy a tower.
/// </summary>
/// <param name="price"> Price of the clicked tower </param>
void MoneyComponent::TryBuy(int price)
{
	if (_balance >= price)
	{
		_balance -= price;

		EventManager::EventData eventData;
		EventManager& eventManager = EventManager::getInstance();
		eventManager.triggerEvent("BuySuccess", eventData);
	}
}

void MoneyComponent::AddCoins(int increase)
{
	_balance += increase;
}

/// <summary>
/// Renders GUI that shows how many coins the player has
/// </summary>
void MoneyComponent::RenderGUI() {
	bool open = true;

	ImGui::SetNextWindowPos(ImVec2(0, 20));
	ImGui::SetNextWindowSize(ImVec2(100, 20));
	ImGui::SetNextWindowBgAlpha(0.0f);

	ImGui::Begin("#MoneyText", &open,
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoInputs);

	std::string displayText = "Coins: " + std::to_string(_balance);

	ImGui::Text(displayText.c_str());
	ImGui::End();
}