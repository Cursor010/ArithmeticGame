#ifndef BLACKDRAGON_H
#define BLACKDRAGON_H

#include "Dragon.h"

class BlackDragon final: public Dragon {
public:
    BlackDragon();

    void generateNewQuestion() override final;
};

#endif