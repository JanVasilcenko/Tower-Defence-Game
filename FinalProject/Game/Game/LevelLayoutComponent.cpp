#include "LevelLayoutComponent.h"
#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/Components/ComponentRendererMesh.h"
#include "RouteFinder.h"
#include "Engine/EventManager.h"
#include "Engine/Components/ComponentPhysicsBody.h"

/// <summary>
/// Initializes the component and sets up the window size and the orthographic size of the camera.
/// </summary>
/// <param name="serializedData"> Data from the JSON </param>
void LevelLayoutComponent::Init(rapidjson::Value& serializedData)
{
	auto engine = MyEngine::Engine::GetInstance();

	// read layout from json
	std::string tilemap = "tilemap";
	LevelLayoutComponent::ReadLayout(serializedData[tilemap.c_str()]);

	// assert that layout has the correct form
	int width = _layout[0].size();
	for (int i = 0; i < _layout.size(); i++)
	{
		assert(width == _layout[i].size() && "LayoutError: All the rows in the layout must have the same length");
	}

	// read window height from json and calculate window width based on layout
	int windowHeight = serializedData["maxWindowHeight"].GetInt();
	float ratio = (float)(_layout[0].size()) / (float)(_layout.size());
	int windowWidth = ratio * windowHeight;
	engine->SetScreenSize(glm::vec2(windowWidth, windowHeight));

	// calculate world size
	_height = (_layout.size()) * _tileSize;
	_width = (_layout[0].size()) * _tileSize;

	_Xoffset = _tileSize/2;
	_Yoffset = _tileSize/2;

	engine->WORLD_SIZE = glm::vec2(_width, _height);
		
	// set size of view volume
	auto camera = engine->GetCamera();
	camera->setOrthographicProjection(_height/2, 0, 1);
		
	// find routes in layout read from json
	LevelLayoutComponent::FindRoutes();

	LevelLayoutComponent::RenderLayout(serializedData);

	LevelLayoutComponent::RenderPath();
}

/// <summary>
/// Go through the layout and create tile game objects. Add obstacles to tiles where the player cannot place a tower 
/// and change the sprite of the normal tiles to decoration sprites. Also add a body to the tiles where towers can be placed
/// so that they can be detected by the MouseController.
/// </summary>
/// <param name="serializedData"> layout data from the JSON </param>
void LevelLayoutComponent::RenderLayout(rapidjson::Value& serializedData)
{
	/*
	* This unfortunately did not work.
	* 
	auto meshRenderer = LevelLayoutComponent::GetGameObject().lock()->CreateComponent<ComponentRendererMesh>().lock();
	meshRenderer->CreateTilemapMesh(m_layout);
	*/

	auto engine = MyEngine::Engine::GetInstance();

	// iterate over layout and render tiles
	// if we come across a buildable tile, we create a specific go for it
	// else we just add grass and sometimes random objects
	for (int i = 0; i < _layout.size(); i++)
	{
		for (int j = 0; j < _layout[0].size(); j++)
		{

			int tileIdx = _layout[i][j];

			glm::vec3 position = glm::vec3(_Xoffset + _tileSize * j - _width / 2, _height / 2 - i * _tileSize - _Yoffset, 0);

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

				//int decorationAmount = rand() % 3;
				//LevelLayoutComponent::AddDecoration("decorations", tile, 10);

			}
			else if (tileIdx == 2)
			{
				LevelLayoutComponent::AddDecoration("obstacles", tile, 1);
			}
		}
	}
}

/// <summary>
/// Add one or multiple random decorations to a game object.
/// </summary>
/// <param name="atlasName"> Name of the atlas that the random sprite will be taken from. </param>
/// <param name="tile"> game object that will be decorated. </param>
/// <param name="amount"> Amount of decorations. </param>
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
			float randomX = -rand() % _tileSize + _tileSize / 2;
			float randomY = -rand() % _tileSize + _tileSize/2;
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

/// <summary>
/// Sets the sprite of the ComponentRendererSprite to a random sprite from a sprite atlas.
/// </summary>
/// <param name="gameObject"> game object whose ComponentRendererSprite's sprite will be changed. </param>
/// <param name="atlasID"> Sprite atlas from which the random sprite will be taken. </param>
void LevelLayoutComponent::SetRandomSpriteFromAtlas(std::shared_ptr<GameObject> gameObject, std::string atlasID)
{
	if (auto renderer = gameObject->FindComponent<ComponentRendererSprite>().lock())
	{
		std::vector<std::string> spriteNames = renderer->GetSpriteNames(atlasID);

		int randomSpriteIdx = rand() % spriteNames.size();  // Modulo to restrict the number of random values to be at most A.size()-1
		std::string randomObject = spriteNames[randomSpriteIdx];

		bool flipped = rand() % 2 > 0;

		renderer->SetSprite(atlasID, randomObject, flipped, 1);
	}
}

/// <summary>
/// Iterate over the routes that were found and create game objects for the path tiles.
/// This is unfortunately also not optimized as it would be much more efficient to have one ComponentRendererMesh with one quad per tile.
/// </summary>
void LevelLayoutComponent::RenderPath()
{
	glm::vec2 screenSize = MyEngine::Engine::GetInstance()->WIN_SIZE;

	for each (auto route in _routes)
	{
		std::vector<glm::dvec3> worldPoints;

		for each (glm::vec2 point in route)
		{
			// calculate world point of the current map-tile position
			glm::vec3 position = glm::vec3(_Xoffset + _tileSize * point.y - _width / 2, _height / 2 - point.x * _tileSize - _Yoffset, 0);
			worldPoints.push_back(position);
			LevelLayoutComponent::RenderTile(_layout[point.x][point.y], position, 1);
		}

		_routeWorldPoints.push_back(worldPoints);
	}

	EventManager::EventData eventData;
	eventData.routes = _routeWorldPoints;
	EventManager& eventManager = EventManager::getInstance();
	eventManager.triggerEvent("WaypointsCreated", eventData);
}

/// <summary>
/// Iterates through layout and stores the JSON array.
/// </summary>
/// <param name="jsonArray"> JSON array that contains the map layout </param>
void LevelLayoutComponent::ReadLayout(rapidjson::Value& jsonArray)
{
	for (auto&& row : jsonArray.GetArray())
	{
		std::vector<int> rowVec;

		for (auto&& elem : row.GetArray())
		{
			rowVec.push_back(elem.GetInt());
		}

		_layout.push_back(rowVec);
	}
}

/// <summary>
/// Call RouteFinder to find the routes.
/// </summary>
void LevelLayoutComponent::FindRoutes()
{
	RouteFinder routeFinder = RouteFinder();
	routeFinder.CalcualteRoutes(_layout);
	_routes = routeFinder.GetRoutes();

	assert(_routes.size() > 0 && "NO VALID ROUTES FOUND IN JSON.");
}

/// <summary>
/// Creates a tile at a position.
/// </summary>
/// <param name="spriteID"> Name of the sprite. </param>
/// <param name="position"> Position of the tile. </param>
/// <param name="spriteOrder"> Order of the sprite. </param>
/// <returns> The created tile. </returns>
std::weak_ptr<GameObject> LevelLayoutComponent::RenderTile(int spriteID, glm::vec3 position, int spriteOrder)
{
	_idCounter++;

	auto engine = MyEngine::Engine::GetInstance();
	auto go = GetGameObject();

	auto tile = engine->CreateGameObject("Tile" + std::to_string(_idCounter), go).lock();

	// set texture in component
	std::string tileName;
	tileName = std::to_string(spriteID) + ".png";

	auto renderer = tile->CreateComponent<ComponentRendererSprite>().lock();
	renderer->SetSprite("tiles", tileName, false, spriteOrder);

	tile->SetPosition(position);

	return tile;
}