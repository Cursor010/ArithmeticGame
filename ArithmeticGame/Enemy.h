#ifndef ENEMY_H
#define ENEMY_H

#include "Attacker.h"
#include <string>

class Enemy : public Attacker {
public:
    Enemy(int health, int attack);

    virtual bool isEnemy() const override final;

    virtual bool checkAnswer(const std::string& answer) const = 0;

    virtual Attacker::Type getType() const override = 0;
    virtual std::string getQuestion() const final;
    virtual std::string getName() const = 0;
    virtual std::string getColor() const = 0;
    virtual int getExperienceReward() const = 0;
    virtual void generateNewQuestion() = 0;
protected:
    std::string quest_;
    std::string answer_;
};

#endif