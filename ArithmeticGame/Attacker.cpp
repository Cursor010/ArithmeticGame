#include "Attacker.h"

Attacker::Attacker(int health, int attack)
    : health(health), maxHealth(health), attackPower(attack) {}

void Attacker::attackTarget(Attacker* target) {
    if (target && target->isAlive()) {
        target->takeDamage(attackPower);
    }
}

bool Attacker::isAlive() const {
    return health > 0;
}

int Attacker::getHealth() const {
    return health;
}

int Attacker::getMaxHealth() const {
    return maxHealth;
}

int Attacker::getAttackPower() const {
    return attackPower;
}

void Attacker::takeDamage(int damage) {
    health -= damage;
    if (health < 0) health = 0;
}