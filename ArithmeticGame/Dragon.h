#ifndef DRAGON_H
#define DRAGON_H

#include "Enemy.h"
#include <string>

class Dragon : public Enemy {
public:
    Dragon(const std::string& color, int health, int attack, int expReward);

    bool checkAnswer(const std::string& answer) const override;

    Type getType() const override;
    std::string getName() const override;
    std::string getColor() const override;
    int getExperienceReward() const override;

    void setAnswer(const std::string& answer);
    void setQuestion(const std::string& question);
private:
    int expReward_;
    std::string color_;
};

#endif