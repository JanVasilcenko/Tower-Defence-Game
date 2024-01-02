#pragma once
#pragma once
#include "Engine/Component.h"
using namespace MyEngine;

class MouseController : public MyEngine::Component {
private:
	glm::vec2 _screenSize;
	b2Vec2 _mousePosition;
	b2Vec2 _clickedPosition;
	std::string _objectMessage; // message of the last physics body that was clicked
	rapidjson::Value _towerData;
	std::shared_ptr<GameObject> _preTower;
	int _towerCounter = 0;
	bool _selectedTower = false;
	b2Body* _clickedBody;

	bool ClickedObject();
	void CreatePreTower();

	EventManager::ListenerID listenerID;
	
public:
	void Init(rapidjson::Value& serializedData) override;
	void KeyEvent(SDL_Event&) override;
};
