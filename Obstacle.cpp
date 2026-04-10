#include "../include/Obstacle.hpp"

Obstacle::Obstacle(ObstacleType type, float startX, float speed)
    : type_(type), speed_(speed)
{
    initShape(startX);
}

void Obstacle::initShape(float startX) {
    float w = 0.f, h = 0.f, y = 0.f;
    sf::Color colour;

    switch (type_) {
        case ObstacleType::MINE:
            w = 35.f; h = 30.f; y = GROUND_Y - h;
            colour = sf::Color(200, 50, 50);
            break;
        case ObstacleType::STONE:
            w = 30.f; h = 55.f; y = GROUND_Y - h;
            colour = sf::Color(130, 130, 130);
            break;
        case ObstacleType::BARBED_WIRE:
            w = 50.f; h = 20.f; y = GROUND_Y - h;
            colour = sf::Color(180, 140, 60);
            break;
        case ObstacleType::DRONE:
            w = 50.f; h = 25.f; y = GROUND_Y - 180.f;
            colour = sf::Color(60, 120, 220);
            break;
        case ObstacleType::BIRD:
            w = 40.f; h = 20.f; y = GROUND_Y - 260.f;
            colour = sf::Color(240, 180, 40);
            break;
        case ObstacleType::EXPLOSION:
            w = 45.f; h = 45.f; y = GROUND_Y - h;
            colour = sf::Color(255, 140, 0);
            break;
    }

    shape_.setSize({ w, h });
    shape_.setPosition({ startX, y });   // SFML 3: braces
    shape_.setFillColor(colour);
    shape_.setOutlineColor(sf::Color::Black);
    shape_.setOutlineThickness(2.f);
}

void Obstacle::update(float dt) {
    // SFML 3: move() takes sf::Vector2f
    shape_.move({ -speed_ * dt * static_cast<float>(FPS), 0.f });

    if (type_ == ObstacleType::EXPLOSION) {
        static float timer = 0.f;
        timer += dt;
        if (static_cast<int>(timer * 8) % 2 == 0)
            shape_.setFillColor(sf::Color(255, 80, 0));
        else
            shape_.setFillColor(sf::Color(255, 200, 0));
    }
}

void Obstacle::draw(sf::RenderWindow& window) const {
    window.draw(shape_);
}

sf::FloatRect Obstacle::getHitbox()   const { return shape_.getGlobalBounds(); }
bool          Obstacle::isOffScreen() const {
    return shape_.getPosition().x + shape_.getSize().x < 0.f;
}
ObstacleType  Obstacle::getType()     const { return type_; }
bool          Obstacle::isAerial()    const {
    return type_ == ObstacleType::DRONE || type_ == ObstacleType::BIRD;
}
