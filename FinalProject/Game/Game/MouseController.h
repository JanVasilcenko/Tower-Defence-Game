#pragma once
#pragma once
#include "Engine/Component.h"

namespace MyEngine {

	class MouseController : public MyEngine::Component {
	private:
		glm::vec2 m_screenSize;
		b2Vec2 m_mousePosition;
		b2Vec2 m_clickedPosition;

		std::string m_objectMessage;
		std::shared_ptr<GameObject> m_preTower;
		
		int m_towerCounter = 0;
		bool m_selectedTower = false;
		b2Body* m_clickedBody;

		rapidjson::Value m_towerData;

		bool ClickedObject();
		void CreatePreTower();

		EventManager::ListenerID listenerID;
	
	public:
		void Init(rapidjson::Value& serializedData) override;
		void KeyEvent(SDL_Event&) override;
	};
}