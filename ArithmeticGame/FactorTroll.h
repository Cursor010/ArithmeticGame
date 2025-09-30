#ifndef FACTORTROLL_H
#define FACTORTROLL_H

#include "Troll.h"
#include <vector>

class FactorTroll final: public Troll {
public:
    FactorTroll();

    bool checkAnswer(const std::string& answer) const override final;
    void generateNewQuestion() override final;

    Type getType() const override final;
    int getExperienceReward() const override final;

private:
    std::vector<int> findFactors(int n) const;
    std::string factorsToString(const std::vector<int>& factors) const;
    
    std::vector<int> factors_;
    int number_;
};

#endif