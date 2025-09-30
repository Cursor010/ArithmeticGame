#include "GreenDragon.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <algorithm>

GreenDragon::GreenDragon() : Dragon("Green", 50, 6, 10) {
    generateNewQuestion();
}

void GreenDragon::generateNewQuestion() {
    srand(time(0));
    int numElements = rand() % 2 + 2;
    int result;
    std::stringstream question;

    if (numElements == 2) {
        int a = rand() % 100 + 1;
        int b = rand() % 100 + 1;
        result = a + b;
        question << a << " + " << b << " = ?";
    }
    else {
        int a = rand() % 100 + 1;
        int b = rand() % 100 + 1;
        int c = rand() % 100 + 1;
        result = a + b + c;
        question << a << " + " << b << " + " << c << " = ?";
    }

    setQuestion(question.str());

    std::stringstream answer;
    answer << result;
    setAnswer(answer.str());
}