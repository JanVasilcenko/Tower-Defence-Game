#include "RouteFinder.h"
#include<iostream>

void RouteFinder::CalcualteRoutes(std::vector<std::vector<int>> layout)
{
	m_layout = layout;
	// start points can only be in last row or the first colomn

	// flag that makes sure that we do not create multiple paths if there are adjecent starting points
	bool justFoundStartingPoint = false;
	
	// we start by going through the last row
	for (int i = 0; i < layout[0].size(); i++)
	{
		m_recursiveOut.clear();


		if (layout[layout.size()-1][i] == 1)
		{
			if (justFoundStartingPoint) continue;

			justFoundStartingPoint = true;

			// we found a new starting point
			m_recursiveOut.push_back(glm::vec2(layout.size() - 1, i));

			// find complete route recursively
			bool success = RouteFinder::FindRouteRec(glm::vec2(layout.size() - 1, i), glm::vec2(layout.size() - 1, i));
			
			if (success)
			{
				m_routes.push_back(m_recursiveOut);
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
		m_recursiveOut.clear();

		if (layout[j][0] == 1)
		{
			if (justFoundStartingPoint) continue;

			justFoundStartingPoint = true;

			// we found a new starting point
			m_recursiveOut.push_back(glm::vec2(j, 0));

			// find complete route recursively
			bool success = RouteFinder::FindRouteRec(glm::vec2(j, 0), glm::vec2(j, 0));

			if (success)
			{
				m_routes.push_back(m_recursiveOut);
			}

		}
		else
		{
			justFoundStartingPoint = false;
		}
	}
}

bool RouteFinder::FindRouteRec(glm::vec2 current, glm::vec2 from)
{
	if (current.x == 0 || current.y == m_layout[0].size()-1)
	{
		// path complete
		m_recursiveOut.push_back(current);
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
					m_recursiveOut.push_back(glm::vec2(newX, newY));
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
			m_recursiveOut.push_back(glm::vec2(newX, newY));
			bool success = RouteFinder::FindRouteRec(glm::vec2(newX, newY), current);
			if (success)
			{
				return true;

			}
		}

	}

	//there is no adjacent paths
	//Backtrack!!
	m_recursiveOut.erase(m_recursiveOut.end() - 1);
	return false;
}

bool RouteFinder::CheckNewPosition(int x, int y, int fromX, int fromY)
{
	if (y == fromY && x == fromX) return false;
	if (x == m_layout.size() || y == -1) return false;

	if (m_layout[x][y] == 1)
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
	return m_routes;
}
