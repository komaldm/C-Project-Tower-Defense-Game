#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <string>
#include "Map.h"
#include "Creature.h"
#include "Pathfinder.h"
#include "Tower.h"

int main() {
    // 1. Setup the window and basic game variables
    sf::RenderWindow window(sf::VideoMode(1050, 800), "My Tower Defense Game");
    sf::Clock clock;
    sf::Clock spawnTimer;
    sf::Font font;
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");

    float materialRed = 150.0f;
    float materialBlue = 100.0f;
    float materialYellow = 50.0f;
    int totalGems = 10;
    bool isGameOver = false;
    int towerSelected = 1;
    float tileSize = 32.0f;

    // 2. Load images
    sf::Texture monsterTexture, tower1Texture, tower2Texture, tower3Texture;
    monsterTexture.loadFromFile("monster.png");
    tower1Texture.loadFromFile("woodtower.png");
    tower2Texture.loadFromFile("stonetower.png");
    tower3Texture.loadFromFile("goldtower.png");

    // 3. Setup map and pathfinding grids
    Map gameMap(25, 25, tileSize);
    gameMap.setupLayout();

    std::vector<Creature> monsters;
    std::vector<Tower> towers;

    std::vector<std::vector<int>> pathGrid(25, std::vector<int>(25, 1));
    std::vector<std::vector<int>> bypassGrid(25, std::vector<int>(25, 1));

    for (int i = 0; i < 25; i = i + 1) {
        for (int j = 0; j < 25; j = j + 1) {
            if (gameMap.grid[i][j].type == 0) {
                pathGrid[i][j] = 0;
                bypassGrid[i][j] = 0;
            }
        }
    }

    sf::Vector2i treasurePosition(12, 12);

    // 4. MAIN GAME LOOP
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Num1) towerSelected = 1;
                if (event.key.code == sf::Keyboard::Num2) towerSelected = 2;
                if (event.key.code == sf::Keyboard::Num3) towerSelected = 3;
            }

            if (isGameOver == false && event.type == sf::Event::MouseButtonPressed) {
                int mouseGridX = event.mouseButton.x / (int)tileSize;
                int mouseGridY = event.mouseButton.y / (int)tileSize;

                if (mouseGridX >= 0 && mouseGridX < 25 && mouseGridY >= 0 && mouseGridY < 25) {
                    bool worldChanged = false;
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) {
                        treasurePosition.x = mouseGridX;
                        treasurePosition.y = mouseGridY;
                        worldChanged = true;
                    }
                    else if (pathGrid[mouseGridY][mouseGridX] == 0) {
                        if (towerSelected == 1 && materialRed >= 30.0f) {
                            towers.push_back(Tower(tower1Texture, { mouseGridX, mouseGridY }, tileSize, 1));
                            materialRed = materialRed - 30.0f; worldChanged = true;
                        }
                        else if (towerSelected == 2 && materialBlue >= 40.0f) {
                            towers.push_back(Tower(tower2Texture, { mouseGridX, mouseGridY }, tileSize, 2));
                            materialBlue = materialBlue - 40.0f; worldChanged = true;
                        }
                        else if (towerSelected == 3 && materialYellow >= 50.0f) {
                            towers.push_back(Tower(tower3Texture, { mouseGridX, mouseGridY }, tileSize, 3));
                            materialYellow = materialYellow - 50.0f; worldChanged = true;
                        }
                        if (worldChanged == true) pathGrid[mouseGridY][mouseGridX] = 1;
                    }

                    if (worldChanged == true) {
                        for (int i = 0; i < (int)monsters.size(); i = i + 1) {
                            if (monsters[i].reachedBoard == true && monsters[i].hasTreasure == false) {
                                int curX = (int)(monsters[i].position.x / tileSize);
                                int curY = (int)(monsters[i].position.y / tileSize);
                                monsters[i].path = Pathfinder::findPath({ curX, curY }, treasurePosition, 25, 25, pathGrid);
                                if (monsters[i].path.empty()) monsters[i].path = Pathfinder::findPath({ curX, curY }, treasurePosition, 25, 25, bypassGrid);
                                monsters[i].currentStep = 0;
                            }
                        }
                    }
                }
            }
        }

        // 5. Spawning
        if (isGameOver == false && monsters.size() < 6 && spawnTimer.getElapsedTime().asSeconds() > 3.0f) {
            Creature mObj(monsterTexture, 80.0f, { 12, 24 }, tileSize);
            mObj.path = { {12, 24}, {24, 24}, {24, 12} };
            monsters.push_back(mObj);
            spawnTimer.restart();
        }

        window.clear();
        gameMap.draw(window);

        // 6. Draw Sidebar and UI bars (All 4 now shown)
        sf::RectangleShape sidebar(sf::Vector2f(250.0f, 800.0f));
        sidebar.setPosition(800.0f, 0.0f);
        sidebar.setFillColor(sf::Color(40, 40, 40));
        window.draw(sidebar);

        float stats[] = { materialRed, materialBlue, materialYellow, (float)totalGems };
        float maxStats[] = { 500.0f, 500.0f, 500.0f, 10.0f };
        sf::Color colors[] = {
    sf::Color(180, 70, 70),   // Muted Brick Red (Mat 1)
    sf::Color(80, 100, 150),  // Slate Blue (Mat 2)
    sf::Color(160, 110, 50),  // Antique Gold/Brown (Mat 3)
    sf::Color(70, 150, 80)    // Forest Green (Gems)
        };
        std::string labels[] = { "Wood Towers", "Stone Towers", "Gold Towers", "Live Hearts" };

        for (int k = 0; k < 4; k++) {
            sf::Text t(labels[k] + ": " + std::to_string((int)stats[k]), font, 18);
            t.setPosition(815.0f, 40.0f + (k * 80.0f));
            window.draw(t);

            sf::RectangleShape bgBar(sf::Vector2f(200.0f, 15.0f));
            bgBar.setPosition(815.0f, 65.0f + (k * 80.0f));
            bgBar.setFillColor(sf::Color(70, 70, 70));
            window.draw(bgBar);

            float fillWidth = (stats[k] / maxStats[k]) * 200.0f;
            if (fillWidth > 200.0f) fillWidth = 200.0f;
            if (fillWidth < 0.0f) fillWidth = 0.0f;

            sf::RectangleShape fgBar(sf::Vector2f(fillWidth, 15.0f));
            fgBar.setPosition(815.0f, 65.0f + (k * 80.0f));
            fgBar.setFillColor(colors[k]);
            window.draw(fgBar);
        }

        // 7. Monster processing
        for (int i = 0; i < (int)monsters.size(); ) {
            bool shouldRemove = false;

            if (isGameOver == false) {
                int oldX = (int)(monsters[i].position.x / tileSize);
                int oldY = (int)(monsters[i].position.y / tileSize);
                monsters[i].update(deltaTime, tileSize);
                int newX = (int)(monsters[i].position.x / tileSize);
                int newY = (int)(monsters[i].position.y / tileSize);

                // Step-damage
                if (monsters[i].reachedBoard == true && (oldX != newX || oldY != newY)) {
                    for (int j = 0; j < (int)towers.size(); j++) {
                        float dx = towers[j].towerPosition.x - monsters[i].position.x;
                        float dy = towers[j].towerPosition.y - monsters[i].position.y;
                        if ((dx * dx + dy * dy) < (towers[j].shootingRange * towers[j].shootingRange)) {
                            if (towers[j].towerType == 1) monsters[i].currentHealth -= 0.2f;
                            else if (towers[j].towerType == 2) monsters[i].currentHealth -= 2.0f;
                            else if (towers[j].towerType == 3) monsters[i].currentHealth -= 7.0f;
                        }
                    }
                }

                // Visual lines
                if (monsters[i].reachedBoard == true) {
                    for (int j = 0; j < (int)towers.size(); j++) {
                        float dx = towers[j].towerPosition.x - monsters[i].position.x;
                        float dy = towers[j].towerPosition.y - monsters[i].position.y;
                        if ((dx * dx + dy * dy) < (towers[j].shootingRange * towers[j].shootingRange)) {
                            sf::Vertex line[] = { {{towers[j].towerPosition.x + 16,towers[j].towerPosition.y + 16},sf::Color::White}, {{monsters[i].position.x + 16,monsters[i].position.y + 16},sf::Color::Red} };
                            window.draw(line, 2, sf::Lines);
                        }
                    }
                }

                // Entrance logic
                if (monsters[i].reachedBoard == false && monsters[i].hasTreasure == false) {
                    float distEnt = std::sqrt(std::pow(monsters[i].position.x - 24.0f * tileSize, 2) + std::pow(monsters[i].position.y - 12.0f * tileSize, 2));
                    if (distEnt < 10.0f) {
                        monsters[i].reachedBoard = true;
                        monsters[i].position = sf::Vector2f(24.0f * tileSize, 12.0f * tileSize);
                        monsters[i].monsterSprite.setPosition(monsters[i].position);
                        sf::Vector2i entranceGrid(23, 12);
                        monsters[i].path = Pathfinder::findPath(entranceGrid, treasurePosition, 25, 25, pathGrid);
                        if (monsters[i].path.empty()) monsters[i].path = Pathfinder::findPath(entranceGrid, treasurePosition, 25, 25, bypassGrid);
                        monsters[i].currentStep = 0;
                    }
                }

                // Treasure pickup
                float dxGem = monsters[i].position.x - (treasurePosition.x * tileSize);
                float dyGem = monsters[i].position.y - (treasurePosition.y * tileSize);
                if (monsters[i].reachedBoard == true && monsters[i].hasTreasure == false && (dxGem * dxGem + dyGem * dyGem) < 400.0f) {
                    monsters[i].hasTreasure = true;
                    totalGems = totalGems - 1;
                    monsters[i].path = Pathfinder::findPath({ (int)(monsters[i].position.x / tileSize), (int)(monsters[i].position.y / tileSize) }, { 0, 12 }, 25, 25, bypassGrid);
                    monsters[i].currentStep = 0;
                }

                // Exit landmark
                float distExit = std::sqrt(std::pow(monsters[i].position.x - 0.0f * tileSize, 2) + std::pow(monsters[i].position.y - 12.0f * tileSize, 2));
                if (monsters[i].hasTreasure == true && monsters[i].reachedBoard == true && distExit < 10.0f) {
                    monsters[i].reachedBoard = false;
                    monsters[i].path = { {0, 12}, {0, 24}, {12, 24} };
                    monsters[i].currentStep = 0;
                }
            }

            // --- FINAL VANISHING CHECKS (FIXED) ---
            if (monsters[i].currentHealth <= 0) {
                materialRed += 20.0f;
                shouldRemove = true;
            }
            else if (monsters[i].hasTreasure == true && monsters[i].reachedBoard == false) {
                // If they are touching the final tile in the tunnel
                float distFinal = std::sqrt(std::pow(monsters[i].position.x - 12.0f * tileSize, 2) + std::pow(monsters[i].position.y - 24.0f * tileSize, 2));
                if (distFinal < 10.0f) {
                    shouldRemove = true;
                }
            }

            if (shouldRemove == true) {
                monsters.erase(monsters.begin() + i);
            }
            else {
                i = i + 1;
            }
        }

        for (int i = 0; i < (int)towers.size(); i++) towers[i].draw(window);
        for (int i = 0; i < (int)monsters.size(); i++) monsters[i].draw(window);

        sf::RectangleShape gemBox(sf::Vector2f(tileSize, tileSize));
        gemBox.setPosition(treasurePosition.x * tileSize, treasurePosition.y * tileSize);
        gemBox.setFillColor(sf::Color::Yellow);
        window.draw(gemBox);

        if (totalGems <= 0) {
            sf::Text msg("GAME OVER", font, 60); msg.setPosition(250, 350);
            window.draw(msg); isGameOver = true;
        }
        window.display();
    }
    return 0;
}