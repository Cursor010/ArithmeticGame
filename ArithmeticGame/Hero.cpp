#include "Hero.h"

Hero::Hero(const std::string& name, int health, int attack)
    : Attacker(health, attack), _name(name), _experience(0) {}

bool Hero::isEnemy() const {
    return false;
}

Attacker::Type Hero::getType() const {
    return Attacker::HERO;
}

std::string Hero::getName() const {
    return _name;
}

std::string Hero::getColor() const {
    return "Blue";
}

int Hero::getExperienceReward() const {
    return 0; // Герой не дает опыта
}

void Hero::gainExperience(int exp) {
    _experience += exp;
}

void Hero::gainHealth(int val) {
    health += val;
}

int Hero::getExperience() const {
    return _experience;
}