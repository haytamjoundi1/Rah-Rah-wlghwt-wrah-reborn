#include "../include/ObstacleManager.hpp"
#include <algorithm>   // std::remove_if

ObstacleManager::ObstacleManager()
    : rng_(std::random_device{}()),
      distSpeed_(OBS_SPEED_MIN, OBS_SPEED_MAX),
      distInterval_(SPAWN_INTERVAL_MIN, SPAWN_INTERVAL_MAX),
      distType_(0, 5),
      spawnTimer_(0.f),
      nextInterval_(randomInterval())
{}

void ObstacleManager::update(float dt) {
    for (auto& obs : obstacles_)
        obs->update(dt);

    // std::remove_if requires <algorithm>
    obstacles_.erase(
        std::remove_if(obstacles_.begin(), obstacles_.end(),
            [](const std::unique_ptr<Obstacle>& o) { return o->isOffScreen(); }),
        obstacles_.end());

    spawnTimer_ += dt;
    if (spawnTimer_ >= nextInterval_) {
        spawnOne();
        spawnTimer_   = 0.f;
        nextInterval_ = randomInterval();
    }
}

void ObstacleManager::draw(sf::RenderWindow& window) const {
    for (const auto& obs : obstacles_)
        obs->draw(window);
}

void ObstacleManager::reset() {
    obstacles_.clear();
    spawnTimer_   = 0.f;
    nextInterval_ = randomInterval();
}

const std::vector<std::unique_ptr<Obstacle>>&
ObstacleManager::getObstacles() const { return obstacles_; }

void ObstacleManager::spawnOne() {
    obstacles_.push_back(
        std::make_unique<Obstacle>(randomType(),
                                   static_cast<float>(WINDOW_WIDTH) + 10.f,
                                   randomSpeed()));
}

float        ObstacleManager::randomInterval() { return distInterval_(rng_); }
float        ObstacleManager::randomSpeed()    { return distSpeed_(rng_); }
ObstacleType ObstacleManager::randomType()     {
    return static_cast<ObstacleType>(distType_(rng_));
}
