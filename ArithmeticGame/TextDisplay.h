#ifndef TEXTDISPLAY_H
#define TEXTDISPLAY_H

#include <SFML/Graphics.hpp>
#include <string>

class TextDisplay {
public:
    TextDisplay(const sf::Font& font, unsigned int characterSize, const sf::Color& color,
        const sf::Vector2f& position, bool centered = false);

    void setString(const std::string& text);
    void setPosition(const sf::Vector2f& position);
    void setColor(const sf::Color& color);
    void draw(sf::RenderWindow& window) const;
    void updateOrigin();

    const std::string& getString() const { return text.getString(); }

private:
    sf::Text text;
    bool centered;
};

#endif