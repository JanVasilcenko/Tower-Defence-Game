#include "Engine/MyEngine.h"
#include "Engine/ComponentFactory.h"
#include "Engine/GameObject.h"
#include "Engine/Components/ComponentRendererSprite.h"
#include "Engine/EventManager.h"

#include "MouseController.h"

#include "SDL.h"

#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtx/matrix_decompose.hpp"
#include "glm/gtx/transform.hpp"
#include "SDL.h"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/euler_angles.hpp"
#include "glm/gtx/transform.hpp"
#include "TowerController.h"


namespace MyEngine {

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



    void MouseController::Init(rapidjson::Value& serializedData) 
    {
        // read json stuff here
        auto engine = MyEngine::Engine::GetInstance();

        m_screenSize = engine->WIN_SIZE;

        m_towerData = serializedData["types"].GetArray()[0];

        m_selectedTower = true;
        m_preTower = engine->CreateGameObject("TEST", GetGameObject()).lock();
        auto renderer = m_preTower->CreateComponent<ComponentRendererSprite>().lock();
        renderer->SetSprite("tiles", "0.png", false, 99);
    }

    // update spawned tower position in updates

    bool MouseController::ClickedObject()
    {
        auto engine = MyEngine::Engine::GetInstance();

        // check if we clicked something

        // Make a small box.
        b2AABB aabb;
        b2Vec2 d;
        d.Set(0.001f, 0.001f);
        aabb.lowerBound = m_mousePosition - d;
        aabb.upperBound = m_mousePosition + d;

        // Query the world for overlapping shapes.
        QueryCallback callback(m_mousePosition);

        b2World* m_world = engine->GetB2World();

        m_world->QueryAABB(&callback, aabb);

        if (callback.m_fixture)
        {
            b2Body* body = callback.m_fixture->GetBody();
            m_clickedPosition = body->GetPosition();
            std::cout << m_clickedPosition.x << " " << m_clickedPosition.y << std::endl;

            std::string* ptrData = static_cast<std::string*>(body->GetUserData());
            m_objectMessage = *ptrData;


            // reset message if it is a tile and we place tower
            if (m_objectMessage == "canBuild" && m_selectedTower)
            {
                void* vp = static_cast<void*>(new std::string("occupied"));
                body->SetUserData(vp);
            }

            return true;
        }

        return false;
    }

    void MouseController::KeyEvent(SDL_Event& event)
    {
        if (event.type == SDL_MOUSEBUTTONDOWN)
        {
            m_objectMessage = "";

            // check if we clicked something that is clickable
            // (right now clickable things just get added some data in form of a string)
            if (!MouseController::ClickedObject())
            {
                return;
            }

            auto engine = MyEngine::Engine::GetInstance();

            if (m_objectMessage == "fire")
            {
                // check for cash

                // it may be bad to have m_preTower as a shared pointer? Idk why but it may be better to have it
                // as a weak pointer. Would be nice to know why
                std::string towerName = "Fire_Tower" + std::to_string(m_towerCounter);
                m_preTower = engine->CreateGameObject(towerName).lock();
                m_towerCounter++;

                // change tower children name so we do not get same name error
                //auto children = m_towerData["children"].GetArray();

                //for (auto& child : children)
                //{
                //    std::string name = towerName + "_" + child["name"].GetString();

                //    child["name"].SetString(name);

                //    std::cout << child["name"].GetString() << std::endl;
                //}

                m_preTower->Init(m_towerData);

                m_preTower->SetPosition(glm::vec3(m_clickedPosition.x * engine->GetPhysicsScale(), m_clickedPosition.y * engine->GetPhysicsScale(), 0));

                std::cout << m_preTower->GetName() << std::endl;

                m_selectedTower = true;
            }

            // we clicked something
            if (m_objectMessage == "canBuild")
            {
                if (!m_selectedTower) return;

                // tower is selected and now tile is clicked -> place tower
                float physicsScale = engine->GetPhysicsScale();
                std::cout << m_clickedPosition.x << " " << m_clickedPosition.y << std::endl;

                auto screenPos = glm::vec3(m_clickedPosition.x * physicsScale, m_clickedPosition.y * physicsScale, 0);
                
                m_preTower->SetPosition(screenPos);
                m_preTower->Update(0.0f); // update go once so that children position get updated corrects
                if (m_towerCounter > 0) m_preTower->FindComponent<TowerController>().lock()->IsInactive = false;
                

                m_selectedTower = false;
            }

        }
        if (event.type == SDL_MOUSEBUTTONUP)
        {
            // nothing here?
        }
        if (event.type == SDL_MOUSEMOTION)
        {
            auto engine = Engine::GetInstance();
            float physicsScale = engine->GetPhysicsScale(); // what is this??
            
            // mouseposition has to be recalculated based on screen size vs world size
            m_mousePosition = b2Vec2(event.motion.x * (engine->WORLD_SIZE.x / engine->WIN_SIZE.x) - engine->WORLD_SIZE.x/2, engine->WORLD_SIZE.y/2 - event.motion.y * (engine->WORLD_SIZE.y / engine->WIN_SIZE.y));
            m_mousePosition = b2Vec2(m_mousePosition.x / physicsScale, m_mousePosition.y / physicsScale);

            if (m_selectedTower)
            {
                m_preTower->SetPosition(glm::vec3(m_mousePosition.x * physicsScale, m_mousePosition.y * physicsScale, 0));
            }
        }
    }

}
