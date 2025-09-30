#include "RedDragon.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <algorithm>

RedDragon::RedDragon() : Dragon("Red", 60, 8, 15) {
    generateNewQuestion();
}

void RedDragon::generateNewQuestion() {
    srand(time(0));
    int numElements = rand() % 2 + 2; // 2 или 3 элемента
    int result;
    std::stringstream question;

    if (numElements == 2) {
        int a = rand() % 100 + 1;
        int b = rand() % 100 + 1;

        // Обеспечиваем неотрицательный результат
        if (a < b) {
            std::swap(a, b);
        }
        result = a - b;
        question << a << " - " << b << " = ?";
    }
    else {
        // Для трех чисел: a - b - c, гарантируем неотрицательный результат
        int a = rand() % 100 + 50; // Начинаем с большего числа
        int b = rand() % 50 + 1;
        int c = rand() % 50 + 1;

        // Убеждаемся, что результат неотрицательный
        while (a - b - c < 0) {
            a = rand() % 100 + 50;
            b = rand() % 50 + 1;
            c = rand() % 50 + 1;
        }
        result = a - b - c;
        question << a << " - " << b << " - " << c << " = ?";
    }

    setQuestion(question.str());

    std::stringstream answer;
    answer << result;
    setAnswer(answer.str());
}