#include "ComponentRendererSprite.h"

#include "Engine/MyEngine.h"

#include "Engine/ResourceManager.h"

void ComponentRendererSprite::Init(rapidjson::Value& serializedData) {

	bool flipped = false;
	int order = 0;

	if (serializedData.HasMember("flipped"))
	{
		flipped = serializedData["flipped"].GetBool();
	}

	if (serializedData.HasMember("order"))
	{
		order = serializedData["order"].GetInt();
		

	}

	SetSprite(
		serializedData["atlas"].GetString(),
		serializedData["sprite"].GetString(),
		flipped,
		order
	);
}

void ComponentRendererSprite::SetSprite(std::string idAtlas, std::string idSprite) {
	SetSprite(idAtlas, idSprite, false, 0);
}

void ComponentRendererSprite::SetSprite(std::string idAtlas, std::string idSprite, bool flipped, int spriteOrder)
{
	if (idAtlas == "SINGLE") {
		auto tex = sre::Texture::create().withFile("data/" + idSprite + ".png")
			.withFilterSampling(false)
			.build();

		auto atlas = sre::SpriteAtlas::createSingleSprite(tex, idSprite, glm::vec2(0, 0));
		MyEngine::ResourceManager::RegisterAtlas(idAtlas, atlas);
	}
	_atlas = MyEngine::ResourceManager::GetAtlas(idAtlas);
	_sprite = _atlas->get(idSprite);
	_sprite.setOrderInBatch(spriteOrder);
	if (idSprite == "35.png")
		_sprite.setFlip({ false, flipped });
	else 
		_sprite.setFlip({ flipped, false });
}

void ComponentRendererSprite::SetScale(glm::vec2 scale)
{
	m_settingSpriteManually = true;
	_sprite.setScale(scale);
}

std::vector<std::string> ComponentRendererSprite::GetSpriteNames(std::string idAtlas)
{
	_atlas = MyEngine::ResourceManager::GetAtlas(idAtlas);
	return _atlas->getNames();
}

void ComponentRendererSprite::Render(sre::RenderPass& renderPass) {
	auto engine = MyEngine::Engine::GetInstance();
	auto gameObject = GetGameObject().lock();
	if (!gameObject)
		return;

	if (!m_settingSpriteManually) _sprite.setScale(gameObject->GetScale());
	_sprite.setRotation(glm::degrees(gameObject->GetEulerAngles().z));
	_sprite.setPosition(gameObject->GetPosition());
	
	engine->AddToSpriteBatch(_sprite);

	// TODO cache builder at engine level and call draw() one time at the end of render calls
	/*auto builder = sre::SpriteBatch::create();
	builder.addSprite(_sprite);
	auto batch = builder.build();
	renderPass.draw(batch, gameObject->transform);*/
}

void ComponentRendererSprite::SetSpritePosition(glm::vec2& pivot) {
	_sprite.setPosition(pivot);
}