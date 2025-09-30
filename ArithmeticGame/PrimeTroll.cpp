#include "PrimeTroll.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <cmath>
#include <algorithm>

PrimeTroll::PrimeTroll() : Enemy(45, 6) {
    // Загрузка шрифта для кнопок (нужно добавить шрифт в проект)
    if (!font.loadFromFile("arial.ttf")) {
        // Fallback если шрифт не загружен
        font.loadFromFile("C:/Windows/Fonts/arial.ttf");
    }

    generateNewQuestion();
    initButtons();
}

void PrimeTroll::initButtons() {
    // Создаем две кнопки
    buttons.clear();
    buttonTexts.clear();

    std::vector<std::string> buttonLabels = { "Yes", "No" };

    for (int i = 0; i < 2; ++i) {
        // Прямоугольник для кнопки
        sf::RectangleShape button(sf::Vector2f(100, 50));
        button.setFillColor(sf::Color(70, 70, 70));
        button.setOutlineColor(sf::Color::White);
        button.setOutlineThickness(2);

        // Текст для кнопки
        sf::Text text;
        text.setFont(font);
        text.setString(buttonLabels[i]);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::White);

        buttons.push_back(button);
        buttonTexts.push_back(text);
    }
}

void PrimeTroll::setButtonPosition(const sf::Vector2f& position) {
    for (size_t i = 0; i < buttons.size(); ++i) {
        buttons[i].setPosition(position.x + i * 120, position.y);

        // Центрируем текст на кнопке
        sf::FloatRect textBounds = buttonTexts[i].getLocalBounds();
        buttonTexts[i].setPosition(
            position.x + i * 120 + 50 - textBounds.width / 2,
            position.y + 25 - textBounds.height / 2
        );
    }
}

void PrimeTroll::drawButtons(sf::RenderWindow& window) const {
    for (size_t i = 0; i < buttons.size(); ++i) {
        window.draw(buttons[i]);
        window.draw(buttonTexts[i]);
    }
}

std::string PrimeTroll::getClickedButton(const sf::Vector2f& mousePos) const {
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (buttons[i].getGlobalBounds().contains(mousePos)) {
            return buttonTexts[i].getString();
        }
    }
    return "";
}

bool PrimeTroll::isEnemy() const {
    return true;
}

Attacker::Type PrimeTroll::getType() const {
    return Attacker::PRIME_TROLL;
}

std::string PrimeTroll::getQuestion() const {
    return _quest;
}

bool PrimeTroll::checkAnswer(const std::string& answer) const {
    std::string lowerAnswer = answer;
    for (char& c : lowerAnswer) {
        c = std::tolower(c);
    }

    if (lowerAnswer == "yes" || lowerAnswer == "y") {
        return _isPrime;
    }
    else if (lowerAnswer == "no" || lowerAnswer == "n") {
        return !_isPrime;
    }
    return false;
}

std::string PrimeTroll::getName() const {
    return "Prime Troll";
}

std::string PrimeTroll::getColor() const {
    return "Gray";
}

int PrimeTroll::getExperienceReward() const {
    return 7;
}

void PrimeTroll::generateNewQuestion() {
    srand(time(0));
    _number = rand() % 30 + 2; // Число от 2 до 31
    _isPrime = checkPrime(_number);

    std::stringstream question;
    question << "Is " << _number << " a prime number? (yes/no)";
    _quest = question.str();

    // Сохраняем правильный ответ
    _answer = _isPrime ? "yes" : "no";
}

bool PrimeTroll::checkPrime(int n) const {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}