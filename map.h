#ifndef MAP_H
#define MAP_H
#include <SFML/Graphics.hpp>
#include <vector>

struct Tile {
    int type; // 0: Grass, 1: Tunnel
    sf::RectangleShape shape;
};

class Map {
public:
    int rows, cols;
    float tileSize;
    std::vector<std::vector<Tile>> grid;

    Map(int r, int c, float size);
    void setupLayout();
    void draw(sf::RenderWindow& window);
};
#endif