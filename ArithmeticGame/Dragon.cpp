#include "Dragon.h"

Dragon::Dragon(const std::string& color, int health, int attack, int expReward)
    : Enemy(health, attack), color_(color), expReward_(expReward) {}

bool Dragon::checkAnswer(const std::string& answer) const {
    return answer == answer_;
}

Attacker::Type Dragon::getType() const {
    if (color_ == "Green") return Attacker::GREEN_DRAGON;
    if (color_ == "Red") return Attacker::RED_DRAGON;
    if (color_ == "Black") return Attacker::BLACK_DRAGON;
    return Attacker::GREEN_DRAGON;
}

std::string Dragon::getName() const {
    return color_ + " Dragon";
}

std::string Dragon::getColor() const {
    return color_;
}

int Dragon::getExperienceReward() const {
    return expReward_;
}

void Dragon::setAnswer(const std::string& answer) {
    answer_ = answer;
}

void Dragon::setQuestion(const std::string& question) {
    quest_ = question;
}