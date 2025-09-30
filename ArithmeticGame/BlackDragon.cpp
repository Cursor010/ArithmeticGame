#include "BlackDragon.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <algorithm>

BlackDragon::BlackDragon() : Dragon("Black", 70, 10, 20) {
    generateNewQuestion();
}

void BlackDragon::generateNewQuestion() {
    srand(time(0));
    int numElements = rand() % 2 + 2; // 2 или 3 элемента
    int result;
    std::stringstream question;

    if (numElements == 2) {
        int a = rand() % 12 + 1;
        int b = rand() % 12 + 1;
        result = a * b;
        question << a << " * " << b << " = ?";
    }
    else {
        // Для трех чисел используем меньшие значения чтобы избежать слишком больших чисел
        int a = rand() % 8 + 1;
        int b = rand() % 8 + 1;
        int c = rand() % 8 + 1;
        result = a * b * c;
        question << a << " * " << b << " * " << c << " = ?";
    }

    setQuestion(question.str());

    std::stringstream answer;
    answer << result;
    setAnswer(answer.str());
}