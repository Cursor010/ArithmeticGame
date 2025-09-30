#include "FactorTroll.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <algorithm>
#include <cmath>

FactorTroll::FactorTroll() : Enemy(50, 7) {
    generateNewQuestion();
}

bool FactorTroll::isEnemy() const {
    return true;
}

Attacker::Type FactorTroll::getType() const {
    return Attacker::FACTOR_TROLL;
}

std::string FactorTroll::getQuestion() const {
    return _quest;
}

bool FactorTroll::checkAnswer(const std::string& answer) const {
    std::vector<int> userFactors;
    std::stringstream ss(answer);
    std::string token;

    while (std::getline(ss, token, ',')) {
        try {
            token.erase(std::remove_if(token.begin(), token.end(), ::isspace), token.end());
            if (!token.empty()) {
                userFactors.push_back(std::stoi(token));
            }
        }
        catch (...) {
            return false;
        }
    }

    std::vector<int> sortedUser = userFactors;
    std::vector<int> sortedCorrect = _factors;
    std::sort(sortedUser.begin(), sortedUser.end());
    std::sort(sortedCorrect.begin(), sortedCorrect.end());

    return sortedUser == sortedCorrect;
}

std::string FactorTroll::getName() const {
    return "Factor Troll";
}

std::string FactorTroll::getColor() const {
    return "Purple";
}

int FactorTroll::getExperienceReward() const {
    return 8;
}

void FactorTroll::generateNewQuestion() {
    srand(time(0));
    _number = rand() % 30 + 10;
    _factors = findFactors(_number);

    std::stringstream question;
    question << "Factors of " << _number << "?\n\t (comma separated)";
    _quest = question.str();
    _answer = factorsToString(_factors);
}

std::vector<int> FactorTroll::findFactors(int n) const {
    std::vector<int> factors;
    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            factors.push_back(i);
        }
    }
    return factors;
}

std::string FactorTroll::factorsToString(const std::vector<int>& factors) const {
    std::stringstream ss;
    for (size_t i = 0; i < factors.size(); i++) {
        if (i > 0) ss << ", ";
        ss << factors[i];
    }
    return ss.str();
}