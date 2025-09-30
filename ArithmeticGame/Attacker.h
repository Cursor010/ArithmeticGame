#ifndef ATTACKER_H
#define ATTACKER_H

#include <string>

class Attacker {
public:
    enum Type {
        HERO,
        GREEN_DRAGON,
        RED_DRAGON,
        BLACK_DRAGON,
        NUMBER_GUESS_TROLL,
        PRIME_TROLL,
        FACTOR_TROLL
    };

    Attacker(int health, int attack);
    virtual ~Attacker() = default;

    virtual bool isEnemy() const = 0;
    bool isAlive() const;

    virtual Type getType() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getColor() const = 0;
    virtual int getExperienceReward() const = 0;
    int getHealth() const;
    int getMaxHealth() const;
    int getAttackPower() const;

    void takeDamage(int damage);
    void attackTarget(Attacker* target);

protected:
    int health_;
    int maxHealth_;
    int attackPower_;
};

#endif