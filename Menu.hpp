#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>
#include "Constants.hpp"

class Menu {
public:
    Menu();
    bool      loadFont(const std::string& fontPath);
    GameState handleEvent(const sf::Event& event, GameState current);
    void      draw(sf::RenderWindow& window) const;
    void      drawAbout(sf::RenderWindow& window) const;

private:
    sf::Font font_;
    bool     fontLoaded_;
    int      selectedIndex_;

    // SFML 3: sf::Text requires font at construction
    std::optional<sf::Text>              titleText_;
    std::vector<sf::Text>                items_;
    std::optional<sf::Text>              aboutText_;

    void buildItems();
    void highlight(int index);
};
