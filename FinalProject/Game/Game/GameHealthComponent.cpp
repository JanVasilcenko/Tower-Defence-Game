#include "GameHealthComponent.h"
#include "Engine/EventManager.h"

void GameHealthComponent::Init(rapidjson::Value& serializedData) {
	EventManager& eventManager = EventManager::getInstance();

	eventManager.startListening("MinionPassed", [this](const EventManager::EventData& data) {
		MinionPassed(data.minionDamage);
	});
	
	if (serializedData.HasMember("health")) {
		maxHealth = serializedData["health"].GetInt();
		health = maxHealth;
	}
}

void GameHealthComponent::MinionPassed(int damage) {
	health -= damage;
	if (health <= 0) {
		EventManager::EventData eventData;
		EventManager& eventManager = EventManager::getInstance();
		eventManager.triggerEvent("GameOver", eventData);

		gameOver = true;
	}
}

void GameHealthComponent::RenderGUI() {
	ImGui::SetNextWindowPos(ImVec2(200, 200));
	ImGui::SetNextWindowSize(ImVec2(100, 100));
	ImGui::SetNextWindowBgAlpha(0.0f);

	bool open = true;

	ImGui::SetNextWindowPos(ImVec2(0, 000));
	ImGui::SetNextWindowSize(ImVec2(100, 20));
	ImGui::SetNextWindowBgAlpha(0.0f);

	ImGui::Begin("#HealthText", &open,
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoInputs);

	std::string displayText = "Health: " + std::to_string(health);

	ImGui::Text(displayText.c_str());
	ImGui::End();

	if (gameOver) {
		bool openButtonWindow = true;

		ImVec2 centerPosition = ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f);
		ImVec2 buttonWindowSize = ImVec2(1200, 800); //Increase window size so borders are not visible
		ImVec2 buttonWindowPos = ImVec2(centerPosition.x - buttonWindowSize.x * 0.5f, centerPosition.y - buttonWindowSize.y * 0.5f);

		ImGui::SetNextWindowPos(buttonWindowPos);
		ImGui::SetNextWindowSize(buttonWindowSize);

		ImGui::Begin("ButtonWindow", &openButtonWindow,
			ImGuiWindowFlags_NoTitleBar |
			ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove |
			ImGuiWindowFlags_NoScrollbar |
			ImGuiWindowFlags_NoSavedSettings);

		float buttonWidth = 250.0f;
		float buttonHeight = 100.0f;

		ImGui::SetCursorPosX((buttonWindowSize.x - buttonWidth) * 0.5f);
		ImGui::SetCursorPosY((buttonWindowSize.y - buttonHeight) * 0.5f);

		if (ImGui::Button("Retry", ImVec2(buttonWidth, buttonHeight))) {
			gameOver = false;
			EventManager::EventData eventData;
			EventManager& eventManager = EventManager::getInstance();
			eventManager.triggerEvent("ResetGame", eventData);

			health = maxHealth;
		}

		ImGui::End();
	}
}

void GameHealthComponent::KeyEvent(SDL_Event& event) {
	if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_r) {
		if (!gameOver) {
			MinionPassed(maxHealth);
		}
	}
		
}

