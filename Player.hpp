#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.hpp"

/**
 * @class Player
 * @brief Represents the player character.
 *
 * Handles input, physics (gravity / jump), ducking, lives, and
 * invincibility frames after a collision.
 */
class Player {
public:
    // ── Lifecycle ──────────────────────────────────────────
    Player();

    void handleInput();
    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    void reset();

    // ── Accessors ──────────────────────────────────────────
    sf::FloatRect getHitbox()  const;
    PlayerState   getState()   const;
    int           getLives()   const;
    bool          isDead()     const;

    // ── Mutators ───────────────────────────────────────────
    /** Called by collision system – removes one life, triggers invincibility */
    void setHurt();

private:
    sf::RectangleShape body_;       ///< visual representation (placeholder)
    sf::Vector2f       position_;   ///< top-left corner of the body
    sf::Vector2f       velocity_;
    PlayerState        state_;
    int                lives_;
    float              invTimer_;   ///< countdown for invincibility frames

    // ── Internal helpers ───────────────────────────────────
    bool  onGround()     const;
    void  applyGravity(float dt);
    void  clampToGround();
    void  syncShape();             ///< update body_ from position_/state_
};
