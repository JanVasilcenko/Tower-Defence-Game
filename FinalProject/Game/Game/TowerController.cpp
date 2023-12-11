#include "TowerController.h"

#include "Engine/ComponentList.h"
#include "Engine/MyEngine.h"

void TowerController::Init(rapidjson::Value& serializedData) {
	
	auto _atlas = serializedData["atlas"].GetString();
	auto _sprites = DeserializeArray(serializedData["sprites"]);
	auto _names = DeserializeArray(serializedData["names"]);
	auto _offsets = DeserializeOffsets(serializedData["offsets"]);
	GenerateTowerComponents(_atlas, _sprites, _names, _offsets);
}

void TowerController::Update(float deltaTime) {
		Shoot();
}
/// <summary>
/// This method creates a tower model based on the serialized data from the scene file.
/// </summary>
/// <param name="atlas"> Atlas data </param>
/// <param name="sprites"> Tower structure sprites </param>
/// <param name="names"> Names of the tower structures </param>
/// <param name="offsets"> Offsets used for structure placement </param>
void TowerController::GenerateTowerComponents(std::string atlas, std::vector<std::string> sprites, std::vector<std::string> names, std::vector<glm::vec3> offsets) {
	auto engine = MyEngine::Engine::GetInstance();
	auto parent = GetGameObject().lock();
	if (!parent)
		return;
	float scale = 0.3f;
	for (int i = 0; i < sprites.size(); i++) {
		auto _tComp = engine->CreateGameObject(names[i], parent).lock();
		_tComp->SetScale(parent->GetScale() * scale);
		_tComp->SetPosition(parent->GetPosition() + offsets[i]);
		if (_tComp->GetName() == "shot") {
			_tComp->SetEulerAngles(glm::vec3(180.f, 0.f, 0.f)); 
			_shot = std::make_shared<MyEngine::GameObject>(*_tComp);
		}

		auto sprite = _tComp->CreateComponent<ComponentRendererSprite>().lock();
		sprite->SetSprite(atlas, sprites[i]);
	}
}

/// <summary>
/// Converts a rapidjson GenericArray into easily iteratable string vector
/// </summary>
/// <param name="arrayData"> The string data to be converted </param>
/// <returns> A std::vector containing generic strings </returns>
std::vector<std::string> TowerController::DeserializeArray(rapidjson::Value& arrayData) {
	assert(arrayData.IsArray() && "Trying to deserialize a vector from non-vector json value");

	std::vector<std::string> ret;
	for (int i = 0; i < arrayData.Size(); ++i)
		ret.push_back(arrayData[i].GetString());

	return ret;
}
std::vector<glm::vec3> TowerController::DeserializeOffsets(rapidjson::Value& arrayData) {
	assert(arrayData.IsArray() && "Trying to deserialize a vector from non-vector json value");

	std::vector<glm::vec3> ret;
	for (int i = 0; i < arrayData.Size(); ++i)
		ret.push_back(glm::vec3(
			arrayData[i][0].GetFloat(),
			arrayData[i][1].GetFloat(),
			arrayData[i][2].GetFloat())
		);

	return ret;
}
	
void TowerController::Shoot() {
	auto parent = GetGameObject().lock();
	
	if (!parent)
		return;
	_shot->SetPosition(_shot->GetPosition() + glm::vec3(0.f, 0.1f, 0.f));
}

void TowerController::GenerateNewShot() {

}
void TowerController::TestEnemy() {

}