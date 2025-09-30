#pragma once
#include "Troll.h"
#include <SFML/Graphics.hpp>
#include <vector>

class PrimeTroll final: public Troll {
public:
    PrimeTroll();

    bool checkAnswer(const std::string& answer) const;
    void generateNewQuestion();

    Attacker::Type getType() const override final;
    int getExperienceReward() const override final;

private:
    bool isPrime_;
    int number_;

    bool checkPrime(int n) const;
};