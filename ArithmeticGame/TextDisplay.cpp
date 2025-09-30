#include "TextDisplay.h"

TextDisplay::TextDisplay(const sf::Font& font, unsigned int characterSize,
    const sf::Color& color, const sf::Vector2f& position, bool centered)
    : centered(centered) {

    text.setFont(font);
    text.setCharacterSize(characterSize);
    text.setFillColor(color);
    text.setPosition(position);

    if (centered) {
        updateOrigin();
    }
}

void TextDisplay::setString(const std::string& str) {
    text.setString(str);
    if (centered) {
        updateOrigin();
    }
}

void TextDisplay::setPosition(const sf::Vector2f& position) {
    text.setPosition(position);
    if (centered) {
        updateOrigin();
    }
}

void TextDisplay::setColor(const sf::Color& color) {
    text.setFillColor(color);
}

void TextDisplay::draw(sf::RenderWindow& window) const {
    window.draw(text);
}

void TextDisplay::updateOrigin() {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.width / 2, 0);
}