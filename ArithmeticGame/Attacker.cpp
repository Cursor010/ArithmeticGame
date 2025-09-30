#include "Attacker.h"

Attacker::Attacker(int health, int attack)
    : health_(health), maxHealth_(health), attackPower_(attack) {}

void Attacker::attackTarget(Attacker* target) {
    if (target && target->isAlive()) {
        target->takeDamage(attackPower_);
    }
}

bool Attacker::isAlive() const {
    return health_ > 0;
}

int Attacker::getHealth() const {
    return health_;
}

int Attacker::getMaxHealth() const {
    return maxHealth_;
}

int Attacker::getAttackPower() const {
    return attackPower_;
}

void Attacker::takeDamage(int damage) {
    health_ -= damage;
    if (health_ < 0) health_ = 0;
}