#include "NumberGuessTroll.h"
#include <cstdlib>
#include <ctime>
#include <sstream>

NumberGuessTroll::NumberGuessTroll() : Enemy(40, 5) {
    generateNewQuestion();
}

bool NumberGuessTroll::isEnemy() const {
    return true;
}

Attacker::Type NumberGuessTroll::getType() const {
    return Attacker::NUMBER_GUESS_TROLL;
}

std::string NumberGuessTroll::getQuestion() const {
    return _quest;
}

bool NumberGuessTroll::checkAnswer(const std::string& answer) const {
    try {
        int userGuess = std::stoi(answer);
        return userGuess == _secretNumber;
    }
    catch (...) {
        return false;
    }
}

std::string NumberGuessTroll::getName() const {
    return "Number Guess Troll";
}

std::string NumberGuessTroll::getColor() const {
    return "Brown";
}

int NumberGuessTroll::getExperienceReward() const {
    return 5;
}

void NumberGuessTroll::generateNewQuestion() {
    srand(time(0));
    _secretNumber = rand() % 3 + 1; // Число от 1 до 3

    std::stringstream question;
    question << "Peek number between 1 and 3.";
    _quest = question.str();

    // Сохраняем правильный ответ
    std::stringstream answer;
    answer << _secretNumber;
    _answer = answer.str();
}