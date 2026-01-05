#include "Map.h"

Map::Map(int totalRows, int totalCols, float sizeOfTile) {
    rows = totalRows;
    cols = totalCols;
    tileSize = sizeOfTile;

    grid.resize(rows, std::vector<Tile>(cols));

    for (int i = 0; i < rows; i = i + 1) {
        for (int j = 0; j < cols; j = j + 1) {
            grid[i][j].type = -1;
            grid[i][j].shape.setSize(sf::Vector2f(tileSize, tileSize));
            grid[i][j].shape.setPosition(j * tileSize, i * tileSize);

            // Empty space: Deep Charcoal
            grid[i][j].shape.setFillColor(sf::Color(25, 25, 30));
            grid[i][j].shape.setOutlineThickness(-0.5f);
            grid[i][j].shape.setOutlineColor(sf::Color(40, 40, 50));
        }
    }
}

void Map::setupLayout() {
    // 1. Deep Emerald Green Board (Walkable Grass)
    // We use a desaturated green. High contrast edges create a "tile" look.
    sf::Color emeraldBase(40, 65, 45);
    sf::Color emeraldEdge(55, 85, 60);

    for (int i = 0; i <= 23; i = i + 1) {
        for (int j = 1; j <= cols - 2; j = j + 1) {
            grid[i][j].type = 0;
            grid[i][j].shape.setFillColor(emeraldBase);
            grid[i][j].shape.setOutlineThickness(-1.0f); // Beveled edge
            grid[i][j].shape.setOutlineColor(emeraldEdge);
        }
    }

    int middleX = cols / 2;
    int connectionRow = 12;

    // 2. Polished Slate Opening Tunnel (Professional Blue)
    sf::Color slateBase(45, 55, 75);
    sf::Color slateEdge(70, 85, 110);

    for (int i = connectionRow; i < rows; i = i + 1) {
        grid[i][cols - 1].shape.setFillColor(slateBase);
        grid[i][cols - 1].shape.setOutlineThickness(-1.5f);
        grid[i][cols - 1].shape.setOutlineColor(slateEdge);
    }
    for (int j = cols - 1; j >= middleX; j = j - 1) {
        grid[24][j].shape.setFillColor(slateBase);
        grid[24][j].shape.setOutlineThickness(-1.5f);
        grid[24][j].shape.setOutlineColor(slateEdge);
    }

    // 3. Ancient Garnet Exit Tunnel (Professional Red/Brown)
    sf::Color garnetBase(75, 45, 40);
    sf::Color garnetEdge(100, 65, 55);

    for (int i = connectionRow; i < rows; i = i + 1) {
        grid[i][0].shape.setFillColor(garnetBase);
        grid[i][0].shape.setOutlineThickness(-1.5f);
        grid[i][0].shape.setOutlineColor(garnetEdge);
    }
    for (int j = 0; j < middleX; j = j + 1) {
        grid[24][j].shape.setFillColor(garnetBase);
        grid[24][j].shape.setOutlineThickness(-1.5f);
        grid[24][j].shape.setOutlineColor(garnetEdge);
    }

    // 4. Glow Landmarks (Refined Glows)
    // Entrance: Sky Blue Glow
    grid[12][24].type = 0;
    grid[12][24].shape.setFillColor(sf::Color(80, 180, 220));

    // Exit: Rose Pink Glow
    grid[12][0].type = 0;
    grid[12][0].shape.setFillColor(sf::Color(220, 80, 120));
}

void Map::draw(sf::RenderWindow& window) {
    for (int i = 0; i < rows; i = i + 1) {
        for (int j = 0; j < cols; j = j + 1) {
            window.draw(grid[i][j].shape);
        }
    }
}