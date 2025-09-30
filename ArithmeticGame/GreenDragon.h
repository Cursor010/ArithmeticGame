#ifndef GREENDRAGON_H
#define GREENDRAGON_H

#include "Dragon.h"

class GreenDragon final: public Dragon {
public:
    GreenDragon();

    void generateNewQuestion() override final;
};

#endif