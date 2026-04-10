#include "../include/HUD.hpp"
#include <sstream>
#include <iomanip>

HUD::HUD() : fontLoaded_(false) {
    buildStaticShapes();
}

bool HUD::loadFont(const std::string& fontPath) {
    if (!font_.openFromFile(fontPath)) return false;
    fontLoaded_ = true;

    // SFML 3: construct sf::Text with font
    timerText_.emplace(font_);
    timerText_->setCharacterSize(28);
    timerText_->setFillColor(sf::Color::White);
    timerText_->setPosition({ static_cast<float>(WINDOW_WIDTH) / 2.f - 70.f, 10.f });

    livesText_.emplace(font_);
    livesText_->setCharacterSize(24);
    livesText_->setFillColor(sf::Color(255, 100, 100));
    livesText_->setPosition({ 10.f, 10.f });

    return true;
}

void HUD::buildStaticShapes() {
    barBg_.setSize({ static_cast<float>(WINDOW_WIDTH - 20), 14.f });
    barBg_.setPosition({ 10.f, static_cast<float>(WINDOW_HEIGHT) - 20.f });
    barBg_.setFillColor(sf::Color(60, 60, 60));
    barBg_.setOutlineColor(sf::Color::White);
    barBg_.setOutlineThickness(1.f);

    barFill_.setSize({ 0.f, 14.f });
    barFill_.setPosition({ 10.f, static_cast<float>(WINDOW_HEIGHT) - 20.f });
    barFill_.setFillColor(sf::Color(72, 199, 116));
}

void HUD::update(float timeLeft, int lives, float distanceCovered) {
    if (fontLoaded_) {
        std::ostringstream ss;
        ss << "Time: " << std::setw(5) << std::fixed
           << std::setprecision(1) << timeLeft << "s";
        timerText_->setString(ss.str());
        timerText_->setFillColor(timeLeft < 10.f
                                 ? sf::Color(255, 80, 80)
                                 : sf::Color::White);

        std::string heartsStr = "Lives: ";
        for (int i = 0; i < lives; ++i) heartsStr += "<3 ";
        livesText_->setString(heartsStr);
    }

    float ratio = std::min(distanceCovered / TOTAL_DISTANCE, 1.f);
    float maxW  = static_cast<float>(WINDOW_WIDTH - 20);
    barFill_.setSize({ maxW * ratio, 14.f });
}

void HUD::draw(sf::RenderWindow& window) const {
    window.draw(barBg_);
    window.draw(barFill_);
    if (fontLoaded_) {
        window.draw(*timerText_);
        window.draw(*livesText_);
    }
}
