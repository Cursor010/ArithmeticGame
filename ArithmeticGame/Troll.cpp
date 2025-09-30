#include "Troll.h"

Troll::Troll(const std::string& name, int health, int attack)
    : Enemy(health, attack), _name(name) {}

std::string Troll::getQuestion() const {
    return _question;
}

bool Troll::checkAnswer(const std::string& answer) const {
    return answer == _answer;
}

std::string Troll::getName() const {
    return _name + " Troll";
}

std::string Troll::getColor() const {
    return "Gray";
}

void Troll::setAnswer(const std::string& answer) {
    _answer = answer;
}

void Troll::setQuestion(const std::string& question) {
    _question = question;
}