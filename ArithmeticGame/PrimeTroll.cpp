#include "PrimeTroll.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <cmath>
#include <algorithm>

PrimeTroll::PrimeTroll() : Troll("PrimeTroll", 45, 6) {
    generateNewQuestion();
}

Attacker::Type PrimeTroll::getType() const {
    return Attacker::PRIME_TROLL;
}

bool PrimeTroll::checkAnswer(const std::string& answer) const {
    std::string lowerAnswer = answer;
    for (char& c : lowerAnswer) {
        c = std::tolower(c);
    }

    if (lowerAnswer == "yes" || lowerAnswer == "y") {
        return isPrime_;
    }
    else if (lowerAnswer == "no" || lowerAnswer == "n") {
        return !isPrime_;
    }
    return false;
}

int PrimeTroll::getExperienceReward() const {
    return 7;
}

void PrimeTroll::generateNewQuestion() {
    srand(time(0));
    number_ = rand() % 30 + 2;
    isPrime_ = checkPrime(number_);

    std::stringstream question;
    question << "Is " << number_ << " a prime number? (yes/no)";
    quest_ = question.str();

    answer_ = isPrime_ ? "yes" : "no";
}

bool PrimeTroll::checkPrime(int n) const {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}