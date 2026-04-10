#include "../include/Menu.hpp"

Menu::Menu() : fontLoaded_(false), selectedIndex_(0) {}

bool Menu::loadFont(const std::string& fontPath) {
    if (!font_.openFromFile(fontPath)) return false;
    fontLoaded_ = true;

    // SFML 3: sf::Text constructed with font reference
    titleText_.emplace(font_);
    titleText_->setString("BUNKER RUN");
    titleText_->setCharacterSize(72);
    titleText_->setFillColor(sf::Color(255, 200, 50));
    titleText_->setStyle(sf::Text::Bold);
    sf::FloatRect tb = titleText_->getLocalBounds();
    titleText_->setOrigin({ tb.size.x / 2.f, 0.f });
    titleText_->setPosition({ static_cast<float>(WINDOW_WIDTH) / 2.f, 80.f });

    buildItems();

    aboutText_.emplace(font_);
    aboutText_->setCharacterSize(20);
    aboutText_->setFillColor(sf::Color::White);
    aboutText_->setPosition({ 80.f, 100.f });
    aboutText_->setString(
        "BUNKER RUN - Survival Runner\n\n"
        "Controls:\n"
        "  UP / SPACE  ->  Jump\n"
        "  DOWN / S    ->  Duck\n"
        "  ESC         ->  Pause / Back to menu\n"
        "  P           ->  Resume\n\n"
        "Objective:\n"
        "  Reach the bunker before the timer runs out.\n"
        "  Dodge: mines, stones, barbed wire, drones, birds, explosions.\n\n"
        "Lives:\n"
        "  You start with 3 lives. Each hit costs one.\n"
        "  After each hit you have 2 seconds of invincibility.\n\n"
        "Press ESC to return to the main menu."
    );

    return true;
}

void Menu::buildItems() {
    const std::vector<std::string> labels = { "PLAY", "ABOUT", "QUIT" };
    items_.clear();
    for (int i = 0; i < static_cast<int>(labels.size()); ++i) {
        // SFML 3: sf::Text(font)
        sf::Text t(font_);
        t.setString(labels[i]);
        t.setCharacterSize(40);
        sf::FloatRect b = t.getLocalBounds();
        t.setOrigin({ b.size.x / 2.f, 0.f });
        t.setPosition({ static_cast<float>(WINDOW_WIDTH) / 2.f,
                        230.f + static_cast<float>(i) * 80.f });
        items_.push_back(std::move(t));
    }
    highlight(0);
}

void Menu::highlight(int index) {
    for (int i = 0; i < static_cast<int>(items_.size()); ++i) {
        items_[i].setFillColor(i == index
                               ? sf::Color(255, 200, 50)
                               : sf::Color(180, 180, 180));
        items_[i].setCharacterSize(i == index ? 48u : 40u);
    }
    selectedIndex_ = index;
}

GameState Menu::handleEvent(const sf::Event& event, GameState current) {
    if (!fontLoaded_) return current;

    const auto* kp = event.getIf<sf::Event::KeyPressed>();
    if (!kp) return current;

    const int n = static_cast<int>(items_.size());

    switch (kp->code) {
        case sf::Keyboard::Key::Up:
            highlight((selectedIndex_ - 1 + n) % n);
            break;
        case sf::Keyboard::Key::Down:
            highlight((selectedIndex_ + 1) % n);
            break;
        case sf::Keyboard::Key::Enter:
            if (selectedIndex_ == 0) return GameState::PLAYING;
            if (selectedIndex_ == 1) return GameState::ABOUT;
            if (selectedIndex_ == 2) return GameState::WIN; // WIN used as QUIT signal
            break;
        case sf::Keyboard::Key::Escape:
            if (current == GameState::ABOUT) return GameState::MENU;
            break;
        default: break;
    }
    return current;
}

void Menu::draw(sf::RenderWindow& window) const {
    if (!fontLoaded_) return;
    window.draw(*titleText_);
    for (const auto& item : items_)
        window.draw(item);
}

void Menu::drawAbout(sf::RenderWindow& window) const {
    if (!fontLoaded_) return;
    window.draw(*aboutText_);
}
