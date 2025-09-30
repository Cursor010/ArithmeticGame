#ifndef FACTORTROLL_H
#define FACTORTROLL_H

#include "Enemy.h"
#include <vector>

class FactorTroll : public Enemy {
private:
    std::string _quest;
    std::string _answer;
    int _number;
    std::vector<int> _factors;

public:
    FactorTroll();

    bool isEnemy() const override;
    Type getType() const override; // Добавлено
    std::string getQuestion() const override;
    bool checkAnswer(const std::string& answer) const override;
    std::string getName() const override;
    std::string getColor() const override;
    int getExperienceReward() const override;
    void generateNewQuestion() override;

private:
    std::vector<int> findFactors(int n) const;
    std::string factorsToString(const std::vector<int>& factors) const;
};

#endif