#include "Pathfinder.h"
#include <cmath>
#include <algorithm>
#include <map>

// This function is the "brain" that tells the monster how to find the treasure
std::vector<sf::Vector2i> Pathfinder::findPath(sf::Vector2i start, sf::Vector2i end, int rows, int cols, const std::vector<std::vector<int>>& gridData) {

    // 1. I need a place to store tiles I'm currently looking at
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openList;

    // This map helps me remember which tile led to which so I can trace the path back
    std::map<int, sf::Vector2i> parentMap;

    // This map stores how many steps it took to reach a specific tile
    std::map<int, int> gScoreMap;

    // First, I turn the start coordinates into a single ID number to keep track of it
    int startID = (start.y * cols) + start.x;

    // I calculate how far the start is from the end just by adding the X and Y distance
    int distToTarget = std::abs(start.x - end.x) + std::abs(start.y - end.y);

    // Put the starting tile into my list to begin the search
    openList.push({ start, 0, distToTarget });
    gScoreMap[startID] = 0;

    // 2. Keep looking at tiles as long as there are more in my list
    while (openList.empty() == false) {

        // I pick the tile that is closest to the treasure and remove it from the list
        Node current = openList.top();
        openList.pop();

        // If I finally hit the target tile, I start building the final path!
        if (current.pos.x == end.x && current.pos.y == end.y) {
            std::vector<sf::Vector2i> finalPath;
            sf::Vector2i tracer = end;

            // I walk backwards from the end to the start using my breadcrumb trail
            while (tracer.x != start.x || tracer.y != start.y) {
                finalPath.push_back(tracer);
                int tracerID = (tracer.y * cols) + tracer.x;
                tracer = parentMap[tracerID];
            }

            // Since I built it backwards, I flip it to face the right way
            std::reverse(finalPath.begin(), finalPath.end());
            return finalPath;
        }

        // 3. Look at the 4 tiles next to me: Down, Up, Right, and Left
        sf::Vector2i directions[4];
        directions[0] = { 0, 1 };
        directions[1] = { 0, -1 };
        directions[2] = { 1, 0 };
        directions[3] = { -1, 0 };

        for (int i = 0; i < 4; i = i + 1) {
            sf::Vector2i neighbor = { current.pos.x + directions[i].x, current.pos.y + directions[i].y };

            // Only check this tile if it is actually on the screen
            if (neighbor.x >= 0 && neighbor.x < cols && neighbor.y >= 0 && neighbor.y < rows) {

                // I treat any tile marked as '1' as a solid wall (towers)
                if (gridData[neighbor.y][neighbor.x] != 1) {

                    int neighborID = (neighbor.y * cols) + neighbor.x;
                    int stepsToHere = current.gScore + 1;

                    // If I haven't been here before, or if I found a shorter way here
                    if (gScoreMap.count(neighborID) == 0 || stepsToHere < gScoreMap[neighborID]) {

                        // Save the step count and remember which tile I came from
                        gScoreMap[neighborID] = stepsToHere;
                        parentMap[neighborID] = current.pos;

                        // Guess how much further it is to the treasure
                        int hScore = std::abs(neighbor.x - end.x) + std::abs(neighbor.y - end.y);

                        // Add this neighbor to the list of tiles to check later
                        openList.push({ neighbor, stepsToHere, hScore });
                    }
                }
            }
        }
    }

    // If I checked everything and can't find a path, return an empty list
    return {};
}