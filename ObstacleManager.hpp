#pragma once
#include <vector>
#include <memory>
#include <random>
#include <SFML/Graphics.hpp>
#include "Obstacle.hpp"

/**
 * @class ObstacleManager
 * @brief Handles procedural spawning and lifecycle of all obstacles.
 *
 * Obstacles are spawned at random intervals (SPAWN_INTERVAL_MIN …
 * SPAWN_INTERVAL_MAX) with random types and random speeds within the
 * configured range.  Off-screen obstacles are removed automatically.
 */
class ObstacleManager {
public:
    ObstacleManager();

    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    void reset();

    /** Returns all active obstacles (read-only). */
    const std::vector<std::unique_ptr<Obstacle>>& getObstacles() const;

private:
    std::vector<std::unique_ptr<Obstacle>> obstacles_;

    // RNG
    std::mt19937                          rng_;
    std::uniform_real_distribution<float> distSpeed_;
    std::uniform_real_distribution<float> distInterval_;
    std::uniform_int_distribution<int>    distType_;

    float spawnTimer_;     ///< time since last spawn
    float nextInterval_;   ///< seconds until next spawn

    void spawnOne();
    float randomInterval();
    float randomSpeed();
    ObstacleType randomType();
};
