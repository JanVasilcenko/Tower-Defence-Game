#include "sre/SpriteAtlas.hpp"

#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"

#include "Game/ComponentController.h"
#include "Game/ComponentFollowTarget.h"
#include "Game/ComponentPlatform.h"
#include "Game/ComponentPlatformMove.h"
#include "Game/ComponentSpline.h"
#include "Game/BuilderGUI.h"

#include "Game/TowerController.h"
#include "Game/MinionController.h"
#include "Game/WaveSpawnerComponent.h"
#include "Game/TowerComponent.h"
#include "Game/ShotController.h"

#include "Game/MouseController.h"
#include "Game/GameHealthComponent.h"
#include "Game/MoneyComponent.h"

using namespace MyEngine;

MyEngine::Engine engine;

int main() {
	MyEngine::ComponentFactory::RegisterComponentOfType("CONTROLLER", []() { return std::make_shared<ComponentController>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("FOLLOW_TARGET", []() { return std::make_shared<ComponentFollowTarget>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("PLATFORM_BUILDER", []() { return std::make_shared<ComponentPlatform>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("MINION_CONTROLLER", []() { return std::make_shared<MinionController>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("PLATFORM_MOVER", []() { return std::make_shared<ComponentPlatformMove>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("SPLINE", []() { return std::make_shared<ComponentSpline>(); });

	MyEngine::ComponentFactory::RegisterComponentOfType("TOWER_CONTROLLER", []() { return std::make_shared<TowerController>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("TOWER_COMPONENT", []() { return std::make_shared<TowerComponent>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("SHOT_CONTROLLER", []() { return std::make_shared<ShotController>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("WAVE_SPAWNER", []() { return std::make_shared<WaveSpawnerComponent>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("GAME_HEALTH", []() { return std::make_shared<GameHealthComponent>(); });


	MyEngine::ComponentFactory::RegisterComponentOfType("MOUSE_CONTROLLER", []() { return std::make_shared<MouseController>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("MONEY_COMPONENT", []() { return std::make_shared<MoneyComponent>(); });
	MyEngine::ComponentFactory::RegisterComponentOfType("BUILD_GUI", []() { return std::make_shared<BuilderGUI>(); });


	engine.Init("data/scene.json");
}
