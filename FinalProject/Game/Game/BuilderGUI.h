#pragma once
#pragma once
#include "Engine/Component.h"

namespace MyEngine {

	class BuilderGUI : public MyEngine::Component {
	private:
		void CreateShotGUI(bool right, bool upper, std::string type);
	public:
		void Init(rapidjson::Value&) override;

	};
}