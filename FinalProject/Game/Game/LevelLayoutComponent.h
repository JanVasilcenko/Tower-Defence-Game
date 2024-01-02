#pragma once
#include "Engine/Component.h"

namespace MyEngine {

	class LevelLayoutComponent : public MyEngine::Component {

	private:
		int m_idCounter = 0;
		int m_Xoffset = 0;
		int m_Yoffset = 0;
		int m_tileSize = 31; // 1 px smaller to avoid gaps
		int m_height;
		int m_width;

		int m_returnedRouteCounter = 0;

		std::vector<std::vector<glm::vec2>> m_routes;
		std::vector<std::vector<glm::dvec3>> m_routeWorldPoints;
		std::vector<std::vector<int>> m_layout;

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

}