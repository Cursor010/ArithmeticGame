#include "Troll.h"

Troll::Troll(const std::string& name, int health, int attack)
    : Enemy(health, attack), name_(name) {}

bool Troll::checkAnswer(const std::string& answer) const {
    return answer == answer_;
}

std::string Troll::getName() const {
    return name_ + " Troll";
}

std::string Troll::getColor() const {
    return "Gray";
}

void Troll::setAnswer(const std::string& answer) {
    answer_ = answer;
}

void Troll::setQuestion(const std::string& question) {
    quest_ = question;
}