#ifndef TOWER_H
#define TOWER_H
#include <SFML/Graphics.hpp>

class Tower {
public:
    sf::Sprite towerSprite;      // The image of the tower
    sf::Vector2f towerPosition;  // The X and Y location on the screen
    float shootingRange;         // How far the tower can see monsters
    int towerType;               // Is it Tower 1, 2, or 3?

    // The Constructor: This runs when we create a new tower
    Tower(sf::Texture& towerTexture, sf::Vector2i gridPosition, float tileSize, int typeNumber) {

        towerType = typeNumber;
        towerSprite.setTexture(towerTexture);

        // 1. Resize the tower image to be LARGER than the grid square
        // We use 1.4f to make it 40% bigger so it stands out
        float scaleMultiplier = 1.4f;
        float widthScale = (tileSize / towerTexture.getSize().x) * scaleMultiplier;
        float heightScale = (tileSize / towerTexture.getSize().y) * scaleMultiplier;
        towerSprite.setScale(widthScale, heightScale);

        // 2. Center the Sprite's Internal Origin
        // This makes sure that when we "set position," it places the CENTER of the tower
        towerSprite.setOrigin(towerTexture.getSize().x / 2.0f, towerTexture.getSize().y / 2.0f);

        // 3. Set the position to the CENTER of the tile
        // We calculate the top-left corner, then add half a tile to get the middle
        towerPosition.x = (gridPosition.x * tileSize) + (tileSize / 2.0f);
        towerPosition.y = (gridPosition.y * tileSize) + (tileSize / 2.0f);
        towerSprite.setPosition(towerPosition);

        // 4. Set how far this specific tower can shoot
        if (towerType == 1) {
            shootingRange = 120.0f; // Short range
        }
        else if (towerType == 2) {
            shootingRange = 150.0f; // Medium range
        }
        else {
            shootingRange = 250.0f; // Long range
        }
    }

    // A simple function to draw the tower onto the window
    void draw(sf::RenderWindow& gameWindow) {
        gameWindow.draw(towerSprite);
    }
};
#endif