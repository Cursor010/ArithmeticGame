#include "HealthBar.h"
#include <sstream>

HealthBar::HealthBar(const sf::Vector2f& size, const sf::Color& backgroundColor,
    const sf::Color& fillColor, const sf::Font& font)
    : font(font), originalSize(size) {

    // Настройка фонового прямоугольника
    background.setSize(size);
    background.setFillColor(backgroundColor);
    background.setOutlineColor(sf::Color::White);
    background.setOutlineThickness(1.5f);

    // Настройка заполнения здоровья
    fill.setSize(size);
    fill.setFillColor(fillColor);

    // Настройка текста
    text.setFont(font);
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::White);

    // Включение сглаживания для всех элементов
    background.setOutlineThickness(1.5f);
    fill.setOutlineThickness(0); // Убираем обводку у заполнения
}

void HealthBar::setPosition(const sf::Vector2f& position) {
    background.setPosition(position);
    fill.setPosition(position);
    text.setPosition(position.x, position.y - 30);
}

void HealthBar::update(float currentHealth, float maxHealth, const std::string& name) {
    float healthPercent = currentHealth / maxHealth;
    fill.setSize(sf::Vector2f(originalSize.x * healthPercent, originalSize.y));

    std::stringstream ss;
    if (!name.empty()) {
        ss << name << " HP: " << static_cast<int>(currentHealth) << "/" << static_cast<int>(maxHealth);
    }
    else {
        ss << "HP: " << static_cast<int>(currentHealth) << "/" << static_cast<int>(maxHealth);
    }
    text.setString(ss.str());
}

void HealthBar::draw(sf::RenderWindow& window) const {
    window.draw(background);
    window.draw(fill);
    window.draw(text);
}

void HealthBar::setSize(const sf::Vector2f& size) {
    originalSize = size;
    background.setSize(size);
    fill.setSize(size);
}