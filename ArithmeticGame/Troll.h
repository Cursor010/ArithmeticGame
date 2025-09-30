#ifndef TROLL_H
#define TROLL_H

#include "Enemy.h"
#include <string>

class Troll : public Enemy {
public:
    Troll(const std::string& name, int health, int attack);

    bool checkAnswer(const std::string& answer) const override;

    std::string getName() const override;
    std::string getColor() const override;
    int getExperienceReward() const override { return 5; }
    virtual void generateNewQuestion() = 0;

protected:
    std::string name_;

    void setAnswer(const std::string& answer);
    void setQuestion(const std::string& question);
};

#endif TROLL_H
