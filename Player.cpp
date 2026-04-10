#include "../include/Player.hpp"

// ─────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────
Player::Player()
    : position_(PLAYER_START_X, GROUND_Y - PLAYER_H),
      velocity_(0.f, 0.f),
      state_(PlayerState::RUNNING),
      lives_(3),
      invTimer_(0.f)
{
    body_.setFillColor(sf::Color(72, 199, 116));   // placeholder green
    body_.setOutlineColor(sf::Color::Black);
    body_.setOutlineThickness(2.f);
    syncShape();
}

// ─────────────────────────────────────────────────────────────
// Input – called once per frame before update()
// ─────────────────────────────────────────────────────────────
void Player::handleInput() {
    if (state_ == PlayerState::DEAD || state_ == PlayerState::HURT) return;

    // Jump: Up arrow or Space
    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
         sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        && onGround())
    {
        velocity_.y = JUMP_VELOCITY;
        position_.y -= 2.f; 
        state_      = PlayerState::JUMPING;
    }

    // Duck: Down arrow or S (only on ground)
    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
         sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        && onGround())
    {
        state_ = PlayerState::DUCKING;
    }
    else if (state_ == PlayerState::DUCKING) {
        state_ = PlayerState::RUNNING;
    }
}

// ─────────────────────────────────────────────────────────────
// Update – physics + timers
// ─────────────────────────────────────────────────────────────
void Player::update(float dt) {
    if (state_ == PlayerState::DEAD) return;

    // Invincibility countdown
    if (invTimer_ > 0.f) {
        invTimer_ -= dt;
        if (invTimer_ <= 0.f && state_ == PlayerState::HURT)
            state_ = PlayerState::RUNNING;
    }

    applyGravity(dt);

    position_ += velocity_ * (dt * static_cast<float>(FPS));   // frame-rate independent movement

    clampToGround();
    syncShape();
}

// ─────────────────────────────────────────────────────────────
// Draw – blink while invincible
// ─────────────────────────────────────────────────────────────
void Player::draw(sf::RenderWindow& window) const {
    // Blink every 0.1 s during invincibility
    if (state_ == PlayerState::HURT &&
        static_cast<int>(invTimer_ * 10) % 2 == 0)
        return;

    window.draw(body_);
}

// ─────────────────────────────────────────────────────────────
// Collision callback
// ─────────────────────────────────────────────────────────────
void Player::setHurt() {
    if (state_ == PlayerState::HURT || state_ == PlayerState::DEAD) return;

    --lives_;
    if (lives_ <= 0) {
        state_ = PlayerState::DEAD;
    } else {
        state_    = PlayerState::HURT;
        invTimer_ = INVINCIBILITY_TIME;
    }
}

// ─────────────────────────────────────────────────────────────
// Reset (for replay)
// ─────────────────────────────────────────────────────────────
void Player::reset() {
    position_  = { PLAYER_START_X, GROUND_Y - PLAYER_H };
    velocity_  = { 0.f, 0.f };
    state_     = PlayerState::RUNNING;
    lives_     = 3;
    invTimer_  = 0.f;
    syncShape();
}

// ─────────────────────────────────────────────────────────────
// Accessors
// ─────────────────────────────────────────────────────────────
sf::FloatRect Player::getHitbox() const { return body_.getGlobalBounds(); }
PlayerState   Player::getState()  const { return state_; }
int           Player::getLives()  const { return lives_; }
bool          Player::isDead()    const { return state_ == PlayerState::DEAD; }

// ─────────────────────────────────────────────────────────────
// Private helpers
// ─────────────────────────────────────────────────────────────
bool Player::onGround() const {
    return position_.y >= GROUND_Y - PLAYER_H - 1.f;
}

void Player::applyGravity(float dt) {
    if (!onGround()) {
        velocity_.y += GRAVITY * (dt * static_cast<float>(FPS));
    } else {
        velocity_.y = 0.f;
        if (state_ == PlayerState::JUMPING)
            state_ = PlayerState::RUNNING;
    }
}

void Player::clampToGround() {
    float maxY = GROUND_Y - PLAYER_H;
    if (position_.y >= maxY) {
        position_.y = maxY;
        velocity_.y = 0.f;
        if (state_ == PlayerState::JUMPING)
            state_ = PlayerState::RUNNING;
    }
}

void Player::syncShape() {
    if (state_ == PlayerState::DUCKING) {
        body_.setSize({ PLAYER_W, PLAYER_DUCK_H });
        body_.setPosition({position_.x, GROUND_Y - PLAYER_DUCK_H});
    } else {
        body_.setSize({ PLAYER_W, PLAYER_H });
        body_.setPosition(position_);
    }
}
