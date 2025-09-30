#ifndef HEALTHBAR_H
#define HEALTHBAR_H

#include <SFML/Graphics.hpp>
#include <string>

class HealthBar {
public:
    HealthBar(const sf::Vector2f& size, const sf::Color& backgroundColor,
        const sf::Color& fillColor, const sf::Font& font);

    void setPosition(const sf::Vector2f& position);
    void update(float currentHealth, float maxHealth, const std::string& name = "");
    void draw(sf::RenderWindow& window) const;
    void setSize(const sf::Vector2f& size);

private:
    sf::RectangleShape background;
    sf::RectangleShape fill;
    sf::Text text;
    sf::Font font;
    sf::Vector2f originalSize;
};

#endif