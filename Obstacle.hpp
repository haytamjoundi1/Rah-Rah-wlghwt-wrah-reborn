#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.hpp"

/**
 * @class Obstacle
 * @brief A single obstacle entity on screen.
 *
 * Each obstacle has a type, a speed, and a rectangular shape used both
 * for rendering and collision detection.  Aerial obstacles (drones, birds)
 * are positioned above the ground line; ground obstacles sit on it.
 */
class Obstacle {
public:
    // ── Lifecycle ──────────────────────────────────────────
    /**
     * @param type     Which kind of obstacle this is.
     * @param startX   Initial horizontal position (usually WINDOW_WIDTH).
     * @param speed    Scroll speed in pixels per frame.
     */
    Obstacle(ObstacleType type, float startX, float speed);

    void update(float dt);
    void draw(sf::RenderWindow& window) const;

    // ── Accessors ──────────────────────────────────────────
    sf::FloatRect getHitbox()   const;
    bool          isOffScreen() const;
    ObstacleType  getType()     const;
    bool          isAerial()    const;   ///< true for DRONE and BIRD

private:
    sf::RectangleShape shape_;
    ObstacleType       type_;
    float              speed_;   ///< pixels per frame (positive = moves left)

    void initShape(float startX);
};
