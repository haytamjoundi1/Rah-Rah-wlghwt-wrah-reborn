#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include "Constants.hpp"

class HUD {
public:
    HUD();
    bool loadFont(const std::string& fontPath);
    void update(float timeLeft, int lives, float distanceCovered);
    void draw(sf::RenderWindow& window) const;

private:
    sf::Font  font_;
    bool      fontLoaded_;

    // SFML 3: sf::Text needs font at construction – use optional
    std::optional<sf::Text> timerText_;
    std::optional<sf::Text> livesText_;

    sf::RectangleShape barBg_;
    sf::RectangleShape barFill_;

    void buildStaticShapes();
};
