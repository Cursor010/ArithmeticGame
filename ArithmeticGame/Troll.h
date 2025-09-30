#ifndef TROLL_H
#define TROLL_H

#include "Enemy.h"
#include <string>

class Troll : public Enemy {
protected:
    std::string _name;
    std::string _question;
    std::string _answer;

public:
    Troll(const std::string& name, int health, int attack);

    std::string getQuestion() const override;
    bool checkAnswer(const std::string& answer) const override;
    std::string getName() const override;
    std::string getColor() const override;
    int getExperienceReward() const override final { return 5; }

protected:
    void setAnswer(const std::string& answer);
    void setQuestion(const std::string& question);
};

#endif