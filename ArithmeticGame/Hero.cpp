#include "Hero.h"

Hero::Hero(const std::string& name, int health, int attack)
    : Attacker(health, attack), name_(name), experience_(0) {}

bool Hero::isEnemy() const {
    return false;
}

Attacker::Type Hero::getType() const {
    return Attacker::HERO;
}

std::string Hero::getName() const {
    return name_;
}

std::string Hero::getColor() const {
    return "Blue";
}

int Hero::getExperienceReward() const {
    return 0;
}

void Hero::gainExperience(int exp) {
    experience_ += exp;
}

void Hero::gainHealth(int val) {
    health_ += val;
}

int Hero::getExperience() const {
    return experience_;
}