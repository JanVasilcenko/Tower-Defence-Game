#include "RouteFinder.h"
#include<iostream>

/// <summary>
/// Goes through the first col and the last row of the level layout and looks for starting points.
/// Then calculates routes.
/// </summary>
/// <param name="layout"> Layout of the level in for of a nested vector </param>
void RouteFinder::CalcualteRoutes(std::vector<std::vector<int>> layout)
{
	_layout = layout;
	// start points can only be in last row or the first colomn

	// flag that makes sure that we do not create multiple paths if there are adjecent starting points
	bool justFoundStartingPoint = false;
	
	// we start by going through the last row
	for (int i = 0; i < layout[0].size(); i++)
	{
		_recursiveOut.clear();

		if (layout[layout.size()-1][i] == 1)
		{
			if (justFoundStartingPoint) continue;

			justFoundStartingPoint = true;

			// we found a new starting point
			_recursiveOut.push_back(glm::vec2(layout.size() - 1, i));

			// find complete route recursively
			bool success = RouteFinder::FindRouteRec(glm::vec2(layout.size() - 1, i), glm::vec2(layout.size() - 1, i));
			
			if (success)
			{
				_routes.push_back(_recursiveOut);
			}
		}
		else
		{
			justFoundStartingPoint = false;
		}
	}

	justFoundStartingPoint = false;
	// go through the first col
	// levae out bottom left corner because it is already included in the other routes
	for (int j = 0; j < layout.size()-1; j++) 
	{
		_recursiveOut.clear();

		if (layout[j][0] == 1)
		{
			if (justFoundStartingPoint) continue;

			justFoundStartingPoint = true;

			// we found a new starting point
			_recursiveOut.push_back(glm::vec2(j, 0));

			// find complete route recursively
			bool success = RouteFinder::FindRouteRec(glm::vec2(j, 0), glm::vec2(j, 0));

			if (success)
			{
				_routes.push_back(_recursiveOut);
			}

		}
		else
		{
			justFoundStartingPoint = false;
		}
	}
}

/// <summary>
/// Recursively finds the root with backtracking.
/// </summary>
/// <param name="current"> Position in the layout that is the last found path position </param>
/// <param name="from"> Position prior to the previous position, which cannot be visited again </param>
/// <returns> True if a complete path was found, false otherwise. </returns>
bool RouteFinder::FindRouteRec(glm::vec2 current, glm::vec2 from)
{
	if (current.x == 0 || current.y == _layout[0].size()-1)
	{
		// path complete
		_recursiveOut.push_back(current);
		return true;
	}
		
	// check if any nbhs except from are parts of the path as well
	int x = current.x;
	int y = current.y;

	for (int i = -1; i < 2; i++)
	{
		int newX = x + i;
		int newY = y;

		if (i == 0)
		{
			// only change y if x is unchanged
			for (int j = -1; j < 2; j++)
			{
				if (j == 0) continue;

				newY = y + j;

				if (CheckNewPosition(newX, newY, from.x, from.y))
				{
					_recursiveOut.push_back(glm::vec2(newX, newY));
					bool success = RouteFinder::FindRouteRec(glm::vec2(newX, newY), current);
					if (success)
					{
						return true;
					}
				}

			}
		}

		if (CheckNewPosition(newX, newY, from.x, from.y))
		{
			_recursiveOut.push_back(glm::vec2(newX, newY));
			bool success = RouteFinder::FindRouteRec(glm::vec2(newX, newY), current);
			if (success)
			{
				return true;

			}
		}

	}

	//there is no adjacent paths
	//Backtrack!!
	_recursiveOut.erase(_recursiveOut.end() - 1);
	return false;
}

/// <summary>
/// Checks if a new position is a path
/// </summary>
/// <param name="x"> current x position </param>
/// <param name="y"> current y position </param>
/// <param name="fromX"> previous x position </param>
/// <param name="fromY"> previous y position </param>
/// <returns> True if the position is a path, false otherwise </returns>
bool RouteFinder::CheckNewPosition(int x, int y, int fromX, int fromY)
{
	if (y == fromY && x == fromX) return false;
	if (x == _layout.size() || y == -1) return false;

	if (_layout[x][y] == 1)
	{
		return true;
	}
	else
	{
		return false;
	}
}

std::vector<std::vector<glm::vec2>> RouteFinder::GetRoutes()
{
	return _routes;
}
