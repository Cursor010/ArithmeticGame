#ifndef BLACKDRAGON_H
#define BLACKDRAGON_H

#include "Dragon.h"

class BlackDragon : public Dragon {
public:
    BlackDragon();
    void generateNewQuestion() override;
};

#endif