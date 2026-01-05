#ifndef CREATURE_H
#define CREATURE_H
#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

class Creature {
public:
    sf::Sprite monsterSprite;        // The image of the monster
    sf::Vector2f position;           // Current X and Y location on screen
    float moveSpeed;                 // How fast the monster walks
    float currentHealth;             // Current HP
    float maxHealth;                 // Starting HP
    bool hasTreasure;                // Did it pick up the yellow gem?
    bool reachedBoard;               // Is it out of the blue tunnel?
    std::vector<sf::Vector2i> path;  // List of tiles to walk through
    int currentStep;                 // Which tile in the path are we moving to?

    // The Constructor: Sets up the monster when it spawns
    Creature(sf::Texture& monsterTexture, float speedValue, sf::Vector2i startGridPos, float tileSize) {
        monsterSprite.setTexture(monsterTexture);

        // Resize monster to fit the tile
        float scale = tileSize / (float)monsterTexture.getSize().x;
        monsterSprite.setScale(scale, scale);

        moveSpeed = speedValue;
        maxHealth = 150.0f;
        currentHealth = maxHealth;
        hasTreasure = false;
        reachedBoard = false;
        currentStep = 0;

        // Set starting position based on grid
        position.x = (float)startGridPos.x * tileSize;
        position.y = (float)startGridPos.y * tileSize;
        monsterSprite.setPosition(position);
    }

    // Update: Moves the monster along its path
    void update(float deltaTime, float tileSize) {
        // Change color to yellow if it has the treasure
        if (hasTreasure == true) {
            monsterSprite.setColor(sf::Color::Yellow);
        }

        // If there are more tiles left in the path
        if (currentStep < (int)path.size()) {
            // Find the X and Y of the next tile we want to reach
            float targetX = (float)path[currentStep].x * tileSize;
            float targetY = (float)path[currentStep].y * tileSize;

            // Calculate direction toward the target
            float directionX = targetX - position.x;
            float directionY = targetY - position.y;

            // Simple distance math: a^2 + b^2 = c^2
            float distance = std::sqrt(directionX * directionX + directionY * directionY);

            // If we are very close to the tile, move to the next one in the list
            if (distance < 2.0f) {
                currentStep = currentStep + 1;
            }
            else {
                // Move the monster toward the target
                position.x = position.x + (directionX / distance) * moveSpeed * deltaTime;
                position.y = position.y + (directionY / distance) * moveSpeed * deltaTime;
                monsterSprite.setPosition(position);
            }
        }
    }

    // Draw: Shows the monster and its health bar
    void draw(sf::RenderWindow& gameWindow) {
        // Draw the monster image
        gameWindow.draw(monsterSprite);

        // Draw Health Bar Background (Red)
        sf::RectangleShape healthBarBack(sf::Vector2f(30.0f, 5.0f));
        healthBarBack.setFillColor(sf::Color::Red);
        healthBarBack.setPosition(position.x, position.y - 12.0f);
        gameWindow.draw(healthBarBack);

        // Draw Health Bar Foreground (Green)
        // Length is based on the percentage of health left
        float healthPercentage = currentHealth / maxHealth;
        sf::RectangleShape healthBarFront(sf::Vector2f(30.0f * healthPercentage, 5.0f));
        healthBarFront.setFillColor(sf::Color::Green);
        healthBarFront.setPosition(position.x, position.y - 12.0f);
        gameWindow.draw(healthBarFront);
    }
};
#endif