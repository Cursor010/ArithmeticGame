#ifndef REDDRAGON_H
#define REDDRAGON_H

#include "Dragon.h"

class RedDragon final : public Dragon {
public:
    RedDragon();

    void generateNewQuestion() override final;
};

#endif