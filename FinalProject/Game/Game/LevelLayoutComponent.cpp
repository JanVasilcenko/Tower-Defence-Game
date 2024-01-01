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

		// read layout from json
		std::string tilemap = "tilemap";
		LevelLayoutComponent::ReadLayout(serializedData[tilemap.c_str()]);

		// assert that layout has the correct form
		int width = m_layout[0].size();
		for (int i = 0; i < m_layout.size(); i++)
		{
			assert(width == m_layout[i].size() && "LayoutError: All the rows in the layout must have the same length");
		}

		// read window height from json and calculate window width based on layout
		int windowHeight = serializedData["maxWindowHeight"].GetInt();
		float ratio = (float)(m_layout[0].size()) / (float)(m_layout.size());
		int windowWidth = ratio * windowHeight;
		engine->SetScreenSize(glm::vec2(windowWidth, windowHeight));

		// calculate world size
		m_height = (m_layout.size()) * m_tileSize;
		m_width = (m_layout[0].size()) * m_tileSize;

		m_Xoffset = m_tileSize/2;
		m_Yoffset = m_tileSize/2;

		engine->WORLD_SIZE = glm::vec2(m_width, m_height);
		
		// set size of view volume
		auto camera = engine->GetCamera();
		camera->setOrthographicProjection(m_height/2, 0, 1);
		
		// find routes in layout read from json
		LevelLayoutComponent::FindRoutes();

		LevelLayoutComponent::RenderLayout(serializedData);

		LevelLayoutComponent::RenderPath();
	}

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

				int tileIdx = m_layout[i][j];

				glm::vec3 position = glm::vec3(m_Xoffset + m_tileSize * j - m_width / 2, m_height / 2 - i * m_tileSize - m_Yoffset, 0);

				// render paths with just grass for now in case there is an invalid path in the json
				auto tile = LevelLayoutComponent::RenderTile(0, position, 0).lock();


				if (tileIdx == 0)
				{
					// buildable
					auto physicsBody = tile->CreateComponent<ComponentPhysicsBody>().lock();

					physicsBody->CreateBody(b2_staticBody, true, glm::vec2(16.0f, 16.0f)); // make it sprite size dependend

					b2Body* body = physicsBody->GetBody();

					// there is no way for us to get the game object from the body
					// by setting the data we can atleast know if we are clicking a clickable thing
					void* vp = static_cast<void*>(new std::string("canBuild"));

					std::string data = "tile";
					body->SetUserData(vp);

					// add decoration
					// but not by placing new Go's on the tile but instead change sprite to predone decoration sprite
					// (if map gets really big, the many Go's drastically reduce frame rate

					LevelLayoutComponent::SetRandomSpriteFromAtlas(tile, "decorations");

					/*
					int decorationAmount = rand() % 3;
					LevelLayoutComponent::AddDecoration("decorations", tile, 10);
					*/

				}
				else if (tileIdx == 2)
				{
					LevelLayoutComponent::AddDecoration("obstacles", tile, 1);
				}
			}
		}
	}

	void LevelLayoutComponent::AddDecoration(std::string atlasName, std::shared_ptr<GameObject> tile, int amount) 
	{
		auto engine = MyEngine::Engine::GetInstance();

		for (int i = 0; i < amount; i++)
		{

			// random obstacles
			std::string objectName = tile->GetName() + "_decoration" + std::to_string(i);
			auto decorationGO = engine->CreateGameObject(objectName, tile).lock();
			decorationGO->SetScale(glm::vec3(0.65f));

			if (amount != 1)
			{
				glm::vec3 parentPosition = tile->GetPosition();
				float randomX = -rand() % m_tileSize + m_tileSize / 2;
				float randomY = -rand() % m_tileSize + m_tileSize/2;
				glm::vec3 position = glm::vec3(parentPosition.x + randomX, parentPosition.y + randomY, 0);
				decorationGO->SetPosition(position);
			}
			else
			{
				decorationGO->SetPosition(tile->GetPosition());
			}

			auto renderer = decorationGO->CreateComponent<ComponentRendererSprite>().lock();
			LevelLayoutComponent::SetRandomSpriteFromAtlas(decorationGO, atlasName);

		}
	}

	void LevelLayoutComponent::SetRandomSpriteFromAtlas(std::shared_ptr<GameObject> gameObject, std::string atlasID)
	{
		auto renderer = gameObject->FindComponent<ComponentRendererSprite>().lock();

		std::vector<std::string> spriteNames = renderer->GetSpriteNames(atlasID);

		int randomSpriteIdx = rand() % spriteNames.size();  // Modulo to restrict the number of random values to be at most A.size()-1
		std::string randomObject = spriteNames[randomSpriteIdx];

		bool flipped = rand() % 2 > 0;

		renderer->SetSprite(atlasID, randomObject, flipped, 1);
	}


	void LevelLayoutComponent::RenderPath()
	{
		// iterate over routes & create GOs for route tiles
		// while doing that also fill routeWorldPoints
		glm::vec2 screenSize = MyEngine::Engine::GetInstance()->WIN_SIZE;

		for each (auto route in m_routes)
		{
			std::vector<glm::dvec3> worldPoints;

			for each (glm::vec2 point in route)
			{
				glm::vec3 position = glm::vec3(m_Xoffset + m_tileSize * point.y - m_width / 2, m_height / 2 - point.x * m_tileSize - m_Yoffset, 0);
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
		auto go = GetGameObject();

		auto tile = engine->CreateGameObject("Tile" + std::to_string(m_idCounter), go).lock();

		// set texture in component
		std::string tileName;
		tileName = std::to_string(spriteID) + ".png";

		auto renderer = tile->CreateComponent<ComponentRendererSprite>().lock();
		renderer->SetSprite("tiles", tileName, false, spriteOrder);

		tile->SetPosition(position);

		return tile;
	}
}