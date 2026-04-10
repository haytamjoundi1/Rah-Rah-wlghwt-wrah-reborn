#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include "Constants.hpp"
#include "Player.hpp"
#include "ObstacleManager.hpp"
#include "HUD.hpp"
#include "Menu.hpp"

class Game {
public:
    Game();
    void run();

private:
    sf::RenderWindow window_;
    sf::Clock        clock_;
    GameState        state_;

    Player          player_;
    ObstacleManager obstacleManager_;
    HUD             hud_;
    Menu            menu_;

    float timeLeft_;
    float distanceCovered_;
    float scrollSpeed_;

    // SFML 3: sf::Text requires a font – store as optional, init after font loads
    sf::Font                  font_;
    bool                      fontLoaded_;
    std::optional<sf::Text>   overlayTitle_;
    std::optional<sf::Text>   overlaySubtitle_;

    sf::RectangleShape sky_;
    sf::RectangleShape groundStrip_;

    void processEvents();
    void update(float dt);
    void render();

    void startGame();
    void gameOver(bool won);
    void checkCollisions();
    void loadAssets();
    void setupOverlayText(std::optional<sf::Text>& t, const std::string& str,
                          unsigned size, sf::Color colour, float y);
};
