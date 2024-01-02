#pragma once
#include <vector>
#include "glm/glm.hpp"

class RouteFinder
{
private:
	std::vector<std::vector<glm::vec2>> _routes;
	std::vector<std::vector<int>> _layout;
	std::vector<glm::vec2> _recursiveOut;

	bool FindRouteRec(glm::vec2 current, glm::vec2 from);
	bool CheckNewPosition(int x, int y, int fromX, int fromY);
public:
	std::vector<std::vector<glm::vec2>> GetRoutes();
	void CalcualteRoutes(std::vector<std::vector<int>> layout);
};
