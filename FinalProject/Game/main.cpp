#include "sre/SpriteAtlas.hpp"

#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"

#include "Game/ComponentController.h"
#include "Game/ComponentFollowTarget.h"
#include "Game/ComponentPlatform.h"
#include "Game/ComponentPlatformMove.h"
#include "Game/ComponentSpline.h"

MyEngine::Engine engine;

int main() {
	engine.Init("data/scene.json");
}
