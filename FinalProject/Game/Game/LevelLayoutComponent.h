#pragma once
#include "Engine/Component.h"
#include "Engine/GameObject.h"
using namespace MyEngine;

class LevelLayoutComponent : public MyEngine::Component {

private:
	int _idCounter = 0;
	int _Xoffset = 0;
	int _Yoffset = 0;
	int _tileSize = 31; // 1 px smaller than the actual sprite to avoid gaps
	int _height;
	int _width;

	std::vector<std::vector<glm::vec2>> _routes;
	std::vector<std::vector<glm::dvec3>> _routeWorldPoints;
	std::vector<std::vector<int>> _layout;

	void FindRoutes();
	void RenderLayout(rapidjson::Value& serializedData);
	void RenderPath();
	void ReadLayout(rapidjson::Value& jsonArray);
	std::weak_ptr<GameObject> RenderTile(int spriteID, glm::vec3 position, int spriteOrder);
	void AddDecoration(std::string atlasName, std::shared_ptr<GameObject> tile, int amount);
	void SetRandomSpriteFromAtlas(std::shared_ptr<GameObject> gameObject, std::string atlasID);
		
public:
	void Init(rapidjson::Value&) override;
	std::vector<glm::dvec3> GetWayPoints();

};