#ifndef GREENDRAGON_H
#define GREENDRAGON_H

#include "Dragon.h"

class GreenDragon : public Dragon {
public:
    GreenDragon();
    void generateNewQuestion() override;
};

#endif