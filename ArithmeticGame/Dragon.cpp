#include "Dragon.h"

Dragon::Dragon(const std::string& color, int health, int attack, int expReward)
    : Enemy(health, attack), _color(color), _expReward(expReward) {}

bool Dragon::isEnemy() const {
    return true;
}

Attacker::Type Dragon::getType() const {
    if (_color == "Green") return Attacker::GREEN_DRAGON;
    if (_color == "Red") return Attacker::RED_DRAGON;
    if (_color == "Black") return Attacker::BLACK_DRAGON;
    return Attacker::GREEN_DRAGON;
}

std::string Dragon::getQuestion() const {
    return _quest;
}

bool Dragon::checkAnswer(const std::string& answer) const {
    return answer == _answer;
}

std::string Dragon::getName() const {
    return _color + " Dragon";
}

std::string Dragon::getColor() const {
    return _color;
}

int Dragon::getExperienceReward() const {
    return _expReward;
}

void Dragon::setAnswer(const std::string& answer) {
    _answer = answer;
}

void Dragon::setQuestion(const std::string& question) {
    _quest = question;
}

void Dragon::generateNewQuestion() {
    // Базовая реализация - пустая
}