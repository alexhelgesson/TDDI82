#pragma once

#include "item.h"
#include "Manager.h"

// #include "Object.h"

class Entity : public Object 
{
    public:
        Entity(double gravity, const sf::Vector2f& spawn_position);
        void update() override;
        void render(sf::RenderTarget &target) override;
};
