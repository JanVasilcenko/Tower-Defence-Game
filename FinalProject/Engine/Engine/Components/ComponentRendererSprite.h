#pragma once

#include "sre/SpriteAtlas.hpp"
#include "sre/Sprite.hpp"

#include "Engine/Component.h"

class ComponentRendererSprite : public MyEngine::Component {
public:
	virtual void Init(rapidjson::Value& serializedData) override;

	// added default init because we don't always want to assign
	// a sprite in the json already
	virtual void Init() { };

	virtual void Render(sre::RenderPass& renderPass) override;

	void SetSprite(std::string idAtlas, std::string idSprite);
	void SetSprite(std::string idAtlas, std::string idSprite, bool flipped, int spriteOrder);
	sre::Sprite* GetSprite() { return &_sprite; }
	void SetSpritePosition(glm::vec2& position);
	void SetScale(glm::vec2 scale);
	std::vector<std::string> GetSpriteNames(std::string idAtlas);

protected:
	sre::Sprite _sprite;

private:
	std::shared_ptr<sre::SpriteAtlas> _atlas;
	bool m_settingSpriteManually = false;
};