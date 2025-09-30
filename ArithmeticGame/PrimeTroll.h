#pragma once
#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <vector>

class PrimeTroll : public Enemy {
private:
    std::string _quest;
    int _number;
    bool _isPrime;
    std::string _answer;

    // Кнопки для ответа
    std::vector<sf::RectangleShape> buttons;
    std::vector<sf::Text> buttonTexts;
    sf::Font font;

    bool checkPrime(int n) const;

public:
    PrimeTroll();
    bool isEnemy() const override;
    Attacker::Type getType() const override;
    std::string getQuestion() const;
    bool checkAnswer(const std::string& answer) const;
    std::string getName() const override;
    std::string getColor() const override;
    int getExperienceReward() const override;
    void generateNewQuestion();

    // Методы для работы с кнопками
    void initButtons();
    void setButtonPosition(const sf::Vector2f& position);
    void drawButtons(sf::RenderWindow& window) const;
    std::string getClickedButton(const sf::Vector2f& mousePos) const;
};