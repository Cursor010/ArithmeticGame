#include "FactorTroll.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <algorithm>
#include <cmath>

FactorTroll::FactorTroll() : Troll("FactorTroll", 50, 7) {
    generateNewQuestion();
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
    std::vector<int> sortedCorrect = factors_;
    std::sort(sortedUser.begin(), sortedUser.end());
    std::sort(sortedCorrect.begin(), sortedCorrect.end());

    return sortedUser == sortedCorrect;
}

Attacker::Type FactorTroll::getType() const {
    return Attacker::FACTOR_TROLL;
}

int FactorTroll::getExperienceReward() const {
    return 8;
}

void FactorTroll::generateNewQuestion() {
    srand(time(0));
    number_ = rand() % 30 + 10;
    factors_ = findFactors(number_);

    std::stringstream question;
    question << "Factors of " << number_ << "?\n\t (comma separated)";
    quest_ = question.str();
    answer_ = factorsToString(factors_);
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