#ifndef HERO_H
#define HERO_H

#include "Attacker.h"
#include <string>

class Hero final: public Attacker {
private:
    std::string _name;
    int _experience;

public:
    Hero(const std::string& name, int health, int attack);

    bool isEnemy() const override final;
    Type getType() const override final; // Добавлено
    std::string getName() const override final;
    std::string getColor() const override final; // Добавлено
    int getExperienceReward() const override final; // Добавлено
    void gainHealth(int val);
    void gainExperience(int exp);
    int getExperience() const;
};

#endif