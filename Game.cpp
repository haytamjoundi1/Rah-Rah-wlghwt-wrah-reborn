#include "../include/Game.hpp"
#include <stdexcept>

Game::Game()
    : window_(sf::VideoMode({ static_cast<unsigned>(WINDOW_WIDTH),
                               static_cast<unsigned>(WINDOW_HEIGHT) }),
              GAME_TITLE),
      state_(GameState::MENU),
      timeLeft_(GAME_DURATION),
      distanceCovered_(0.f),
      scrollSpeed_(200.f),
      fontLoaded_(false)
{
    window_.setFramerateLimit(FPS);

    sky_.setSize({ static_cast<float>(WINDOW_WIDTH),
                   static_cast<float>(WINDOW_HEIGHT) });
    sky_.setFillColor(sf::Color(30, 30, 50));

    groundStrip_.setSize({ static_cast<float>(WINDOW_WIDTH), GROUND_HEIGHT });
    groundStrip_.setPosition({ 0.f, GROUND_Y });
    groundStrip_.setFillColor(sf::Color(80, 60, 40));

    loadAssets();
}

void Game::loadAssets() {
    const std::string fontPath = "assets/fonts/arial.ttf";
    if (font_.openFromFile(fontPath)) {
        fontLoaded_ = true;
        menu_.loadFont(fontPath);
        hud_.loadFont(fontPath);

        // SFML 3: construct sf::Text with font in place
        setupOverlayText(overlayTitle_,    "", 60, sf::Color::White,
                         WINDOW_HEIGHT / 2.f - 60.f);
        setupOverlayText(overlaySubtitle_, "", 30, sf::Color(200, 200, 200),
                         WINDOW_HEIGHT / 2.f + 20.f);
    }
}

void Game::run() {
    while (window_.isOpen()) {
        float dt = clock_.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional<sf::Event> opt = window_.pollEvent()) {
        const sf::Event& event = *opt;

        if (event.is<sf::Event::Closed>())
            window_.close();

        if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {

            if (kp->code == sf::Keyboard::Key::Escape) {
                if      (state_ == GameState::PLAYING) state_ = GameState::PAUSED;
                else if (state_ == GameState::PAUSED ||
                         state_ == GameState::ABOUT)   state_ = GameState::MENU;
            }

            if (state_ == GameState::PAUSED &&
                kp->code == sf::Keyboard::Key::P)
                state_ = GameState::PLAYING;

            if ((state_ == GameState::GAME_OVER || state_ == GameState::WIN)) {
                if (kp->code == sf::Keyboard::Key::Enter)  startGame();
                if (kp->code == sf::Keyboard::Key::Escape) state_ = GameState::MENU;
            }

            if (state_ == GameState::MENU &&
                kp->code == sf::Keyboard::Key::Q)
                window_.close();
        }

        if (state_ == GameState::MENU || state_ == GameState::ABOUT) {
            GameState next = menu_.handleEvent(event, state_);
            if (next == GameState::WIN && state_ == GameState::MENU) {
                window_.close(); return;
            }
            if (next == GameState::PLAYING && state_ == GameState::MENU)
                startGame();
            else
                state_ = next;
        }
    }
}

void Game::update(float dt) {
    if (state_ != GameState::PLAYING) return;

    timeLeft_ -= dt;
    if (timeLeft_ <= 0.f) { timeLeft_ = 0.f; gameOver(false); return; }

    distanceCovered_ += scrollSpeed_ * dt;
    if (distanceCovered_ >= TOTAL_DISTANCE) {
        distanceCovered_ = TOTAL_DISTANCE;
        gameOver(true);
        return;
    }

    player_.handleInput();
    player_.update(dt);
    if (player_.isDead()) { gameOver(false); return; }

    obstacleManager_.update(dt);
    checkCollisions();
    hud_.update(timeLeft_, player_.getLives(), distanceCovered_);
}

void Game::checkCollisions() {
    sf::FloatRect playerBox = player_.getHitbox();
    playerBox.position.x += 5.f;
    playerBox.position.y += 5.f;
    playerBox.size.x     -= 10.f;
    playerBox.size.y     -= 10.f;

    for (const auto& obs : obstacleManager_.getObstacles()) {
        sf::FloatRect obsBox = obs->getHitbox();
        obsBox.position.x += 5.f;
        obsBox.position.y += 5.f;
        obsBox.size.x     -= 10.f;
        obsBox.size.y     -= 10.f;

        if (playerBox.findIntersection(obsBox)) {
            player_.setHurt();
            break;
        }
    }
}

void Game::render() {
    window_.clear(sf::Color(20, 20, 40));
    window_.draw(sky_);
    window_.draw(groundStrip_);

    if (state_ == GameState::MENU) {
        menu_.draw(window_);
    }
    else if (state_ == GameState::ABOUT) {
        menu_.drawAbout(window_);
    }
    else if (state_ == GameState::PLAYING || state_ == GameState::PAUSED) {
        obstacleManager_.draw(window_);
        player_.draw(window_);
        hud_.draw(window_);

        if (state_ == GameState::PAUSED && overlayTitle_) {
            overlayTitle_->setString("PAUSED");
            overlaySubtitle_->setString("Press P to resume  |  ESC for menu");
            window_.draw(*overlayTitle_);
            window_.draw(*overlaySubtitle_);
        }
    }
    else if (state_ == GameState::GAME_OVER && overlayTitle_) {
        overlayTitle_->setString("GAME OVER");
        overlayTitle_->setFillColor(sf::Color(255, 80, 80));
        overlaySubtitle_->setString("ENTER to retry  |  ESC for menu");
        window_.draw(*overlayTitle_);
        window_.draw(*overlaySubtitle_);
    }
    else if (state_ == GameState::WIN && overlayTitle_) {
        overlayTitle_->setString("YOU MADE IT!");
        overlayTitle_->setFillColor(sf::Color(72, 199, 116));
        overlaySubtitle_->setString("ENTER to play again  |  ESC for menu");
        window_.draw(*overlayTitle_);
        window_.draw(*overlaySubtitle_);
    }

    window_.display();
}

void Game::startGame() {
    player_.reset();
    obstacleManager_.reset();
    timeLeft_        = GAME_DURATION;
    distanceCovered_ = 0.f;
    state_           = GameState::PLAYING;
}

void Game::gameOver(bool won) {
    state_ = won ? GameState::WIN : GameState::GAME_OVER;
}

void Game::setupOverlayText(std::optional<sf::Text>& t, const std::string& str,
                             unsigned size, sf::Color colour, float y) {
    // SFML 3: sf::Text must be constructed with a font reference
    t.emplace(font_);
    t->setString(str);
    t->setCharacterSize(size);
    t->setFillColor(colour);
    t->setStyle(sf::Text::Bold);
    sf::FloatRect b = t->getLocalBounds();
    t->setOrigin({ b.size.x / 2.f, 0.f });
    t->setPosition({ static_cast<float>(WINDOW_WIDTH) / 2.f, y });
}
