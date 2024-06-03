#pragma once

#include "Manager.h"
#include "Object.h"

class Entity : public Object 
{
public:
    Entity(double gravity, const sf::Vector2f& spawn_position)
        : Object{gravity, position}
    {
        set_position(spawn_position);
    };

    virtual ~Entity() = default;
    virtual void update() = 0;
    virtual void handle_collision(std::unique_ptr<Object> & obj) = 0;

};