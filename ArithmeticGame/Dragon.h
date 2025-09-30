#ifndef DRAGON_H
#define DRAGON_H

#include "Enemy.h"
#include <string>

class Dragon : public Enemy {
private:
    std::string _color;
    std::string _quest;
    std::string _answer;
    int _expReward;

public:
    Dragon(const std::string& color, int health, int attack, int expReward);

    bool isEnemy() const override;
    Type getType() const override; // Добавлено
    std::string getQuestion() const override;
    bool checkAnswer(const std::string& answer) const override;
    std::string getName() const override;
    std::string getColor() const override;
    int getExperienceReward() const override;
    virtual void generateNewQuestion() override;

    void setAnswer(const std::string& answer);
    void setQuestion(const std::string& question);
};

#endif