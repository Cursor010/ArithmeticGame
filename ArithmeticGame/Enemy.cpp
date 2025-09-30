#include "Enemy.h"

Enemy::Enemy(int health, int attack) : Attacker(health, attack) {}

bool Enemy::isEnemy() const {
    return true;
}