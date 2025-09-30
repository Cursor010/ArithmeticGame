#ifndef HERO_H
#define HERO_H

#include "Attacker.h"
#include <string>

class Hero final: public Attacker {
public:
    Hero(const std::string& name, int health, int attack);

    bool isEnemy() const override final;

    void gainHealth(int val);
    void gainExperience(int exp);

    Type getType() const override final;
    std::string getName() const override final;
    std::string getColor() const override final;
    int getExperienceReward() const override final;
    int getExperience() const;
private:
    std::string name_;
    int experience_;
};

#endif