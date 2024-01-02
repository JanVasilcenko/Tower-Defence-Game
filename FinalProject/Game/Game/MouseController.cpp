#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/EventManager.h"
#include "MouseController.h"
#include "TowerController.h"

/// <summary>
/// This QueryCallback class is taken from the box2d-Testbed example.
/// </summary>
class QueryCallback : public b2QueryCallback
{
public:
    QueryCallback(const b2Vec2& point)
    {
        m_point = point;
        m_fixture = NULL;
    }

    bool ReportFixture(b2Fixture* fixture)
    {
        b2Body* body = fixture->GetBody();
        if (body->GetType() == b2_staticBody)
        {
            bool inside = fixture->TestPoint(m_point);
            if (inside)
            {
                m_fixture = fixture;

                // We are done, terminate the query.
                return false;
            }
        }

        // Continue the query.
        return true;
    }

    b2Vec2 m_point;
    b2Fixture* m_fixture;
};

/// <summary>
/// Initialize MouseController and store the tower data from the json so tower can later be created on click.
/// </summary>
/// <param name="serializedData"> Data from Json that contains the tower data</param>
void MouseController::Init(rapidjson::Value& serializedData) 
{
    auto engine = MyEngine::Engine::GetInstance();

    _screenSize = engine->WIN_SIZE;
    _towerData = serializedData["types"].GetArray()[0];

    EventManager& eventManager = EventManager::getInstance();

    // listen to buy success event
    eventManager.startListening("BuySuccess", [this](const EventManager::EventData& data) {
        MouseController::CreatePreTower();
        });
}

/// <summary>
/// Creates an inactive tower.
/// This function only gets called when the MoneyComponent starts the "BuySuccess" event.
/// </summary>
void MouseController::CreatePreTower()
{
    auto engine = Engine::GetInstance();

    std::string towerName = "Fire_Tower" + std::to_string(_towerCounter);
    _preTower = engine->CreateGameObject(towerName, GetGameObject()).lock();
    _towerCounter++;

    _preTower->Init(_towerData);
    _preTower->SetPosition(glm::vec3(_clickedPosition.x * engine->GetPhysicsScale(), _clickedPosition.y * engine->GetPhysicsScale(), 0));

    _selectedTower = true;
}

/// <summary>
/// Checks if an object with a physics body was clicked by querying the world for an overlapping fixture.
/// </summary>
/// <returns> True if an object was clicked, false otherwise. </returns>
bool MouseController::ClickedObject()
{
    auto engine = MyEngine::Engine::GetInstance();

    // Make a small box.
    b2AABB aabb;
    b2Vec2 d;
    d.Set(0.001f, 0.001f);
    aabb.lowerBound = _mousePosition - d;
    aabb.upperBound = _mousePosition + d;

    // Query the world for overlapping shapes.
    QueryCallback callback(_mousePosition);

    b2World* m_world = engine->GetB2World();

    m_world->QueryAABB(&callback, aabb);

    if (callback.m_fixture)
    {
        _clickedBody = callback.m_fixture->GetBody();
        _clickedPosition = _clickedBody->GetPosition();

        std::string* ptrData = static_cast<std::string*>(_clickedBody->GetUserData());
        _objectMessage = *ptrData;

        // reset message if it is a tile and we place tower
        if (_objectMessage == "canBuild" && _selectedTower)
        {
            void* vp = static_cast<void*>(new std::string("occupied"));
            _clickedBody->SetUserData(vp);
        }

        return true;
    }

    return false;
}

void MouseController::KeyEvent(SDL_Event& event)
{
    if (event.type == SDL_MOUSEBUTTONDOWN)
    {
        _objectMessage = "";

        // check if we clicked something that is clickable
        // (right now clickable things just get added some data in form of a string)
        if (!MouseController::ClickedObject())
        {
            return;
        }

        auto engine = MyEngine::Engine::GetInstance();

        if (_objectMessage == "fire" && !_selectedTower)
        {
            // check for cash 
            EventManager::EventData eventData;
            EventManager& eventManager = EventManager::getInstance();
            eventData.price = 100; // change it
            eventManager.triggerEvent("BuyRequest", eventData);
        }

        // place tower
        if (_objectMessage == "canBuild" )
        {
            if (!_selectedTower) return;

            // tower is selected and now tile is clicked -> place tower
            float physicsScale = engine->GetPhysicsScale();

            auto screenPos = glm::vec3(_clickedPosition.x * physicsScale, _clickedPosition.y * physicsScale, 0);
                
            _preTower->SetPosition(screenPos);
            _preTower->Update(0.0f); // update Go once so that children positions get updated correctly
            if (_towerCounter > 0) _preTower->FindComponent<TowerController>().lock()->IsInactive = false;
            _preTower->FindComponent<TowerController>().lock()->_tileBody = _clickedBody;
                
            _selectedTower = false;
        }

    }
    if (event.type == SDL_MOUSEMOTION)
    {
        auto engine = Engine::GetInstance();
        float physicsScale = engine->GetPhysicsScale(); // what is this??
            
        // mouseposition has to be recalculated based on screen size vs world size
        _mousePosition = b2Vec2(event.motion.x * (engine->WORLD_SIZE.x / engine->WIN_SIZE.x) - engine->WORLD_SIZE.x/2, engine->WORLD_SIZE.y/2 - event.motion.y * (engine->WORLD_SIZE.y / engine->WIN_SIZE.y));
        _mousePosition = b2Vec2(_mousePosition.x / physicsScale, _mousePosition.y / physicsScale);

        if (_selectedTower)
        {
            _preTower->SetPosition(glm::vec3(_mousePosition.x * physicsScale, _mousePosition.y * physicsScale, 0));
        }
    }
}