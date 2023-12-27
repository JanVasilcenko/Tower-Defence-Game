#include "LevelLayoutComponent.h"
#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "RouteFinder.h"
#include "Engine/EventManager.h"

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

	void LevelLayoutComponent::Init(rapidjson::Value& serializedData)
	{
		LevelLayoutComponent::RenderLayout(serializedData);
		auto engine = MyEngine::Engine::GetInstance();

		glm::vec2 screenSize = engine->GetScreenSize();
	}

	// todo screen size / tile computation factor hmmm

	// Do you guys think it makes sense, performance wise, 
	// to have one large ground map that you render and then only the path and the builable spots on top?

	void LevelLayoutComponent::RenderLayout(rapidjson::Value& serializedData)
	{
		m_layout.clear();
		std::string tilemap = "tilemap";

		// read layout from json
		LevelLayoutComponent::ReadLayout(serializedData[tilemap.c_str()]);

		// get routes <- we should also get waypoints here
		LevelLayoutComponent::FindRoutes();

		// iterate over routes & create GOs for route tiles
		// while doing that also fill routeWorldPoints
		glm::vec2 screenSize = MyEngine::Engine::GetInstance()->GetScreenSize();
		int height = screenSize.y - 11;
		int width = screenSize.x + 20; 
		for each (auto route in m_routes)
		{
			std::vector<glm::dvec3> worldPoints;

			for each (glm::vec2 point in route)
			{
				glm::vec3 position = glm::vec3((point.y + 1) * m_distBetweenTiles - width / 2, height - (point.x + 1) * m_distBetweenTiles, 0);
				worldPoints.push_back(position);

				// this works fine for now, gotta find out what's up with the screen size
				// and why there is always a bit of overlap????
				LevelLayoutComponent::RenderTile(m_layout[point.x][point.y], serializedData, position);
			}

			m_routeWorldPoints.push_back(worldPoints);
		}

		for (int i = 0; i < 14; i++)
		{
			std::vector<glm::dvec3> waypoints = LevelLayoutComponent::GetWayPoints();
			std::vector<glm::vec2> vec2Waypoints;

			for (const auto& waypoint : waypoints) {
				// Convert dvec3 to vec2 by keeping the x and y components
				glm::vec2 vec2Point = glm::vec2(waypoint.x, waypoint.y);
				vec2Waypoints.push_back(vec2Point);
			}
		}

		EventManager::EventData eventData;
		eventData.routes = m_routeWorldPoints;
		EventManager& eventManager = EventManager::getInstance();
		eventManager.triggerEvent("WaypointsCreated", eventData);
	}

	void LevelLayoutComponent::ReadLayout(rapidjson::Value& jsonArray)
	{
		for (auto&& row : jsonArray.GetArray())
		{
			std::vector<int> rowVec;

			for (auto&& elem : row.GetArray())
			{
				rowVec.push_back(elem.GetInt());
			}

			m_layout.push_back(rowVec);
		}
	}

	// no loops!
	// should there be a route class?
	void LevelLayoutComponent::FindRoutes()
	{
		RouteFinder routeFinder = RouteFinder();
		routeFinder.CalcualteRoutes(m_layout);
		m_routes = routeFinder.GetRoutes();
	}

	std::vector<glm::dvec3> LevelLayoutComponent::GetWayPoints() 
	{
		m_returnedRouteCounter++;
		return m_routeWorldPoints[m_returnedRouteCounter % m_routes.size()];
	}


	void LevelLayoutComponent::RenderTile(int spriteID, rapidjson::Value& serializedData, glm::vec3 position)
	{
		m_idCounter++;

		auto engine = MyEngine::Engine::GetInstance();

		// create gameobject
		auto cubeGO = engine->CreateGameObject("Tile" + std::to_string(m_idCounter));

		// asign ComponentRenderMesh to it
		auto& component = std::make_shared<ComponentRendererSprite>();
		component->Init();
		
		// set texture in component
		std::string tileName;

		if (spriteID > 9)
		{
			tileName = std::to_string(spriteID) + ".png";
		}
		else
		{
			tileName = "0" + std::to_string(spriteID) + ".png";
		}
		//component->SetSprite("tiles", tileName);
		dynamic_cast<ComponentRendererSprite*>(component.get())->SetSprite("tiles", tileName);
		glm::vec2 scale = glm::vec2(2, 2);
		//component->GetSprite()->setScale(scale);
		dynamic_cast<ComponentRendererSprite*>(component.get())->SetScale(scale);

		if (auto locked = cubeGO.lock())
		{
			locked->AddComponent(component);
			auto transform = locked->transform;
			locked->transform = glm::translate(position);
			// question for myself. When do the new game objects get initiated. Do they?
			// prob no bc we call init on the component ourself a few lines above
		}
	}
}