#ifndef REDDRAGON_H
#define REDDRAGON_H

#include "Dragon.h"

class RedDragon : public Dragon {
public:
    RedDragon();
    void generateNewQuestion() override;
};

#endif