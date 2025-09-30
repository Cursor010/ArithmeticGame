#include "NumberGuessTroll.h"
#include <cstdlib>
#include <ctime>
#include <sstream>

NumberGuessTroll::NumberGuessTroll() : Troll("NumberGuessTroll", 40, 5) {
    generateNewQuestion();
}

Attacker::Type NumberGuessTroll::getType() const {
    return Attacker::NUMBER_GUESS_TROLL;
}

bool NumberGuessTroll::checkAnswer(const std::string& answer) const {
    try {
        int userGuess = std::stoi(answer);
        return userGuess == secretNumber_;
    }
    catch (...) {
        return false;
    }
}

int NumberGuessTroll::getExperienceReward() const {
    return 5;
}

void NumberGuessTroll::generateNewQuestion() {
    srand(time(0));
    secretNumber_ = rand() % 3 + 1;

    std::stringstream question;
    question << "Peek number between 1 and 3.";
    quest_ = question.str();

    std::stringstream answer;
    answer << secretNumber_;
    answer_ = answer.str();
}