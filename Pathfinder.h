#ifndef PATHFINDER_H
#define PATHFINDER_H

#include <vector>
#include <SFML/Graphics.hpp>
#include <queue>
#include <map>

// This struct stores info about one square during the path search
struct Node {
    sf::Vector2i pos; // The X and Y location of this square
    int gScore;       // How many steps we took from the start
    int hScore;       // A guess of how many steps are left to the treasure

    // The total score (lower is better)
    int fScore() const {
        return gScore + hScore;
    }

    // This helps the computer pick the best square to check next
    bool operator>(const Node& other) const {
        return fScore() > other.fScore();
    }
};

class Pathfinder {
public:
    // This function acts as the "brain" to find a path through the grass
    static std::vector<sf::Vector2i> findPath(sf::Vector2i start, sf::Vector2i end, int rows, int cols, const std::vector<std::vector<int>>& gridData);
};

#endif