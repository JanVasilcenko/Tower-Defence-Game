#include "BuilderGUI.h"

#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/EventManager.h"
#include "Engine/Components/ComponentPhysicsBody.h"

void BuilderGUI::Init(rapidjson::Value& serializedData)
{
	auto engine = Engine::GetInstance();

	//_scale = serializedData["scale"].GetFloat();
	auto gameObject = GetGameObject().lock();
	glm::vec3 position = glm::vec3(-engine->WORLD_SIZE.x * 0.5f, -engine->WORLD_SIZE.y * 0.5f, 0);

	// set position of the gui according to screensize
	gameObject->SetPosition(position);
	// spawn four clickable game objects that represent each tower

	BuilderGUI::CreateButtonGUI(true, true, "mud");
	BuilderGUI::CreateButtonGUI(true, false, "rock");
	BuilderGUI::CreateButtonGUI(false, true, "fire");
	BuilderGUI::CreateButtonGUI(false, false, "iron");
}

/// <summary>
/// Creates a GUI game object, that the player can click to buy a tower.
/// Adds a physics body with the tower type set as the m_userData.
/// </summary>
/// <param name="right"> Indicates if the button is on the right </param>
/// <param name="upper"> Indicates if the button is up or down </param>
/// <param name="type"> The type of the tower that can be build </param>
void BuilderGUI::CreateButtonGUI(bool right, bool upper, std::string type)
{
	auto engine = Engine::GetInstance();
	auto go = GetGameObject();

	float xOffsetFactor = 1.0f;
	float yOffsetFactor = 1.0f;
	float scalingFactor = go.lock()->GetScale().x * 0.3f;
		
	// button position depends on parent size
	auto parentRenderer = go.lock()->FindComponent<ComponentRendererSprite>().lock();
	auto spriteSize = parentRenderer->GetSprite()->getSpriteSize();

	float posOffsetX = spriteSize.x / 1.5f * scalingFactor / 1.2f;
	float posOffsetY = spriteSize.y / 1.5f * scalingFactor / 1.0f;
		
	// precalculated offset factors dependent on position
	if (right)	xOffsetFactor = 5.0f;
	if (upper)	yOffsetFactor = 4.1f;

	auto shotGUI = engine->CreateGameObject(type + "Button", go).lock();
	shotGUI->SetScale(glm::vec3(scalingFactor));
		
	auto renderer = shotGUI->CreateComponent<ComponentRendererSprite>().lock();
	renderer->SetSprite("shots", type + ".png", false, 100);

	spriteSize = renderer->GetSprite()->getSpriteSize();

	auto parentPosition = go.lock()->GetPosition();
		
	glm::vec3 position = glm::vec3(parentPosition.x + xOffsetFactor * posOffsetX, parentPosition.y + yOffsetFactor * posOffsetY, 0);

	shotGUI->SetPosition(position);

	auto bodyComponent = shotGUI->CreateComponent<ComponentPhysicsBody>().lock();
	float bodySizeExtraFactor = 0.6f;
	bodyComponent->CreateBody(b2_staticBody, true, glm::vec2(spriteSize.x * scalingFactor * bodySizeExtraFactor, spriteSize.y * scalingFactor * bodySizeExtraFactor));
	auto body = bodyComponent->GetBody();
		
	void* vp = static_cast<void*>(new std::string(type));
	body->SetUserData(vp);
}