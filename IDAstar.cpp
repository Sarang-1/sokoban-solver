#include "Sokoban.h"

// Define a constant for "Infinity" when a path is a dead end
const int INF = 999999;

int Sokoban::SearchIDA(Stage& current, int g, int bound, list<Stage>& path, std::unordered_set<Stage, StageHash>& visited)
{
	// Calculate heuristic and total cost (f)
	GetBoxes(current);
	GetRobot(current);
	ManhattanDistance(current); 
	int f = g + current.h;

	// If the cost exceeds our current threshold, return the cost to update the next bound
	if (f > bound) return f;

	// If we solved the puzzle, return 0 (Success marker)
	if (CheckIfEnd(current)) return 0;

	int minBound = INF;
	Stage nextMoves[4] = { MoveRight(current), MoveUp(current), MoveLeft(current), MoveDown(current) };

	for (int i = 0; i < 4; i++)
	{
		Stage& nextState = nextMoves[i];
		
		// Skip invalid moves or states we've already visited in this branch
		if (nextState.GetIsDead() || visited.find(nextState) != visited.end()) continue;

		// Mark as visited and add to our current path
		visited.insert(nextState);
		path.push_back(nextState);

		// Recursively search deeper
		int t = SearchIDA(nextState, g + 1, bound, path, visited);

		// If success bubbles up, pass it along
		if (t == 0) return 0; 
		
		// Track the lowest bound that exceeded our limit
		if (t < minBound) minBound = t;

		// Backtrack: Remove from path and visited set for the next iteration
		path.pop_back();
		visited.erase(nextState);
	}

	return minBound;
}

bool Sokoban::IDAStar(Stage& current, list<Stage>& closedList)
{
	time(&begin);

	// Get initial heuristic bound
	GetBoxes(current);
	GetRobot(current);
	ManhattanDistance(current);
	int bound = current.h;

	std::unordered_set<Stage, StageHash> visited;
	
	// Initial state setup
	closedList.push_back(current);
	visited.insert(current);

	cout << "Starting IDA* Search..." << endl;

	while (true)
	{
		// SearchIDA will return 0 if found, or the next bound threshold
		int t = SearchIDA(current, 0, bound, closedList, visited);
		
		if (t == 0) // Solution found
		{
			time(&end);
			cout << "IDA* has found a solution. Outputting to IDAStar_Output.txt now..." << endl;
			OutputList(closedList, "IDAStar");
			return true;
		}
		if (t == INF) // No solution exists
		{
			cout << "IDA* search could not find a solution. Exiting now..." << endl;
			return false;
		}
		
		// Increase the threshold and try again
		bound = t; 
	}
}