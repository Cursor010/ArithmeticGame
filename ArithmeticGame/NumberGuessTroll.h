#ifndef NUMBERGUESSTROLL_H
#define NUMBERGUESSTROLL_H

#include "Troll.h"

class NumberGuessTroll final: public Troll {
public:
    NumberGuessTroll();

    bool checkAnswer(const std::string& answer) const override final;
    void generateNewQuestion() override;

    Attacker::Type getType() const override final;
    int getExperienceReward() const override final; 

private:
    int secretNumber_;
};

#endif