#pragma once
#include "Engine/Component.h"

namespace MyEngine {

	class LevelLayoutComponent : public MyEngine::Component {
		void Init(rapidjson::Value&) override;

	private:
		int m_idCounter = 0;
		int m_distBetweenTiles = 64;

		int m_returnedRouteCounter = 0;

		std::vector<std::vector<glm::vec2>> m_routes;
		std::vector<std::vector<glm::dvec3>> m_routeWorldPoints;
		std::vector<std::vector<int>> m_layout;

		void FindRoutes();
		void RenderLayout(rapidjson::Value& serializedData);
		void ReadLayout(rapidjson::Value& jsonArray);
		void RenderTile(int spriteID, rapidjson::Value& serializedData, glm::vec3 position);
	
	public:
		std::vector<glm::dvec3> GetWayPoints();

	};

}