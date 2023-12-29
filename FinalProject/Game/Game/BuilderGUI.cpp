#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/EventManager.h"
#include "Engine/Components/ComponentPhysicsBody.h"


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

	void BuilderGUI::Init(rapidjson::Value&)
	{
		
		auto go = GetGameObject();
		auto engine = Engine::GetInstance();

		float scalingFactor = 0.4f;
		go.lock()->SetScale(glm::vec3(scalingFactor));

		// down scale sprite
		auto renderer = go.lock()->FindComponent<ComponentRendererSprite>().lock();

		auto spriteSize = renderer->GetSprite()->getSpriteSize();

		float spriteOffsetX = spriteSize.x * scalingFactor;
		float spriteOffsetY = spriteSize.y * scalingFactor;

		glm::vec2 screenSize = engine->WIN_SIZE;

		// get the 320 and 240 from somewhere
		glm::vec3 position = glm::vec3(-engine->WORLD_SIZE.x * 0.5f, -engine->WORLD_SIZE.y * 0.5f, 0);

		// set position of the gui according to screensize
		go.lock()->SetPosition(position);
		// spawn four clickable game objects that represent each tower

		BuilderGUI::CreateShotGUI(true, true, "mud");
		BuilderGUI::CreateShotGUI(true, false, "rock");
		BuilderGUI::CreateShotGUI(false, true, "fire");
		BuilderGUI::CreateShotGUI(false, false, "iron");
	}

	void BuilderGUI::CreateShotGUI(bool right, bool upper, std::string type)
	{
		auto engine = Engine::GetInstance();
		auto go = GetGameObject();

		// welcome to the realm of magic numbers

		float xOffsetFactor = 1.0f;
		float yOffsetFactor = 1.0f;
		float scalingFactor = 0.4f * 0.3f;
		
		auto parentRenderer = go.lock()->FindComponent<ComponentRendererSprite>().lock();
		auto spriteSize = parentRenderer->GetSprite()->getSpriteSize();

		float posOffsetX = spriteSize.x / 1.5f * scalingFactor / 1.2f;
		float posOffsetY = spriteSize.y / 1.5f * scalingFactor / 1.0f;
		
		if (right)
		{
			xOffsetFactor = 5.0f;
		}

		if (upper)
		{
			yOffsetFactor = 4.1f;
		}

		auto shotGUI = engine->CreateGameObject(type + "GO", go).lock();
		shotGUI->SetScale(glm::vec3(scalingFactor));
		
		auto renderer = shotGUI->CreateComponent<ComponentRendererSprite>().lock();
		renderer->SetSprite("shots", type + ".png", false, 100);

		spriteSize = renderer->GetSprite()->getSpriteSize();

		auto parentPosition = go.lock()->GetPosition();
		
		glm::vec3 position = glm::vec3(parentPosition.x + xOffsetFactor * posOffsetX, parentPosition.y + yOffsetFactor * posOffsetY, 0);

		shotGUI->SetPosition(position);

		auto bodyComponent = shotGUI->CreateComponent<ComponentPhysicsBody>().lock();
		float bodySizeExtraFactor = 0.6f;
		bodyComponent->CreateBody(b2_staticBody, false, glm::vec2(spriteSize.x * scalingFactor * bodySizeExtraFactor, spriteSize.y * scalingFactor * bodySizeExtraFactor));
		auto body = bodyComponent->GetBody();
		
		void* vp = static_cast<void*>(new std::string(type));
		body->SetUserData(vp);
	}

}