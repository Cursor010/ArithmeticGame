#ifndef NUMBERGUESSTROLL_H
#define NUMBERGUESSTROLL_H

#include "Enemy.h"

class NumberGuessTroll : public Enemy {
private:
    std::string _quest;
    std::string _answer;
    int _secretNumber;

public:
    NumberGuessTroll();

    bool isEnemy() const override;
    Attacker::Type getType() const override; // Добавлено
    std::string getQuestion() const override;
    bool checkAnswer(const std::string& answer) const override;
    std::string getName() const override;
    std::string getColor() const override;
    int getExperienceReward() const override;

    void generateNewQuestion() override;
};

#endif