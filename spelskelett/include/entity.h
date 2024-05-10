#include "Object.h"

#ifndef ENTITY_H
#define ENTITY_H


class Entity : public Object
{

    public:
        Entity(double gravity, double jump, .png, point spawn);

    private:
        Point pos;

};


#endif 