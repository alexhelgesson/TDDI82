#include "entity.h"
#ifndef PLAYER_H
#define PLAYER_H


class Player : public Entity
{
    public:
        movement(keyboard);

    private:
        double jump;
        double gravity;


};

#endif