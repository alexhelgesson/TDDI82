#include "Game.h"


#ifndef OBJECT_H
#define OBJECT_H



class Object : public Game
{
    public:
        AABB hitbox();
        virtual kollision(AABB a, AABB b);
        get_spawn();
        get_figur(.png);
        virual set_spawn(Point &p) = 0;
        get_hitbox();
        Sprite(AABB &hitbox, map<string,string> &png);


    private:

        struct Point
        {
            double x;
            double y;
        }

};



#endif