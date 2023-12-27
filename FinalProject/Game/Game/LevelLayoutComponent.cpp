#include "LevelLayoutComponent.h"
#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "RouteFinder.h"
#include "Engine/EventManager.h"
#include "BuildingField.h"

#include "Engine/Components/ComponentPhysicsBody.h"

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
		auto engine = MyEngine::Engine::GetInstance();

		std::string tilemap = "tilemap";
		// read layout from json
		LevelLayoutComponent::ReadLayout(serializedData[tilemap.c_str()]);

		// DONT LET DESIGNERS BREAK THE GAME; ENSURE THAT ALL ROWS ARE THE SAME LENGTH!!
		// set window size according to layout size

		float windowHeight = 500.0f;
		int ratio = m_layout.size() / m_layout[0].size();
		m_width = ratio * windowHeight;
		m_height = windowHeight;

		float tileSizeFactor = m_tileSize * m_layout.size() / windowHeight;

		engine->SetScreenSize(glm::vec2(m_width, m_height));

		m_width *= tileSizeFactor;
		m_height *= tileSizeFactor;

		// get routes
		LevelLayoutComponent::FindRoutes();

		LevelLayoutComponent::RenderLayout(serializedData);

		LevelLayoutComponent::RenderPath();

		// hehe, setting the screen size before placing the tiles messes up the dimensions a bit
		// setting the screen size when they are all placed just scales it
		//engine->SetScreenSize(glm::vec2(ratio * 640, 640)); // fuck scaling screen later, messes up physicsposition

	}

	// todo screen size / tile computation factor hmmm

	// Do you guys think it makes sense, performance wise, 
	// to have one large ground map that you render and then only the path and the builable spots on top?

	void LevelLayoutComponent::RenderLayout(rapidjson::Value& serializedData)
	{
		auto engine = MyEngine::Engine::GetInstance();
		std::srand(std::time(0)); // use current time as seed for random generator

		// iterate over layout and render tiles
		// if we come across a buildable tile, we create a specific go for it
		// else we just add grass and sometimes random objects
		for (int i = 0; i < m_layout.size(); i++)
		{
			for (int j = 0; j < m_layout[0].size(); j++)
			{
				if (m_idCounter > 50)
				{
					int a = 0;
				}

				int tileIdx = m_layout[i][j];

				glm::vec3 position = glm::vec3(m_offset + m_tileSize * j - m_width / 2, m_height / 2 - i * m_tileSize - m_offset, 0);

				// render paths with just grass for now in case there is an invalid path in the json
				int renderedTile = tileIdx;
				if (tileIdx == 1)
				{
					renderedTile = 0;
				}

				auto tile = LevelLayoutComponent::RenderTile(renderedTile, position, 0).lock();


				if (tileIdx == 2)
				{
					// buildable
					auto physicsBody = tile->CreateComponent<ComponentPhysicsBody>().lock();

					physicsBody->CreateBody(b2_staticBody, false, glm::vec2(16.0f, 16.0f)); // make it sprite size dependend

					b2Body* body = physicsBody->GetBody();

					// there is no way for us to get the game object from the body
					// by setting the data we can atleast know if we are clicking a clickable thing
					void* vp = static_cast<void*>(new std::string("canBuild"));

					std::string data = "tile";
					body->SetUserData(vp);
				}
				else if (tileIdx == 0)
				{
					// grass tile + random objects
					std::string objectName = tile->GetName() + "_decoration";
					auto decorationGO = engine->CreateGameObject(objectName, tile).lock();
					decorationGO->SetPosition(tile->GetPosition());

					auto renderer = decorationGO->CreateComponent<ComponentRendererSprite>().lock();

					std::vector<std::string> spriteNames = tile->FindComponent<ComponentRendererSprite>().lock()->GetSpriteNames("objects");
					
					int randomPos = std::rand() % spriteNames.size();  // Modulo to restrict the number of random values to be at most A.size()-1
					std::string randomObject = spriteNames[randomPos];

					renderer->SetSprite("objects", randomObject, false, 1);
				}
			}
		}
	}

	void LevelLayoutComponent::RenderPath()
	{
		// iterate over routes & create GOs for route tiles
		// while doing that also fill routeWorldPoints
		glm::vec2 screenSize = MyEngine::Engine::GetInstance()->GetScreenSize();

		for each (auto route in m_routes)
		{
			std::vector<glm::dvec3> worldPoints;

			for each (glm::vec2 point in route)
			{
				glm::vec3 position = glm::vec3(m_offset + m_tileSize * point.y - m_width / 2, m_height / 2 - point.x * m_tileSize - m_offset, 0);
				worldPoints.push_back(position);

				// this works fine for now, gotta find out what's up with the screen size
				// and why there is always a bit of overlap????
				LevelLayoutComponent::RenderTile(m_layout[point.x][point.y], position, 1);
			}

			m_routeWorldPoints.push_back(worldPoints);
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


	std::weak_ptr<GameObject> LevelLayoutComponent::RenderTile(int spriteID, glm::vec3 position, int spriteOrder)
	{
		m_idCounter++;

		auto engine = MyEngine::Engine::GetInstance();

		auto tile = engine->CreateGameObject("Tile" + std::to_string(m_idCounter)).lock();

		// set texture in component
		std::string tileName;
		tileName = std::to_string(spriteID) + ".png";

		auto renderer = tile->CreateComponent<ComponentRendererSprite>().lock();
		renderer->SetSprite("tiles", tileName, false, spriteOrder);

		tile->SetPosition(position);

		return tile;
	}
}