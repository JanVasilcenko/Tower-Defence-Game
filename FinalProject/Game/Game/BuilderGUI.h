#pragma once
#include "Engine/Component.h"
using namespace MyEngine;

class BuilderGUI : public MyEngine::Component {
private:
	float _scale;
	void CreateButtonGUI(bool right, bool upper, std::string type);
public:
	void Init(rapidjson::Value&) override;
};
