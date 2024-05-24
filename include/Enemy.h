#pragma once

#include "Entity.h"


class Enemy : public Entity 
{
    public:
        Enemy(double gravity, const sf::Vector2f& position);
        virtual ~Enemy() = default;
        void update(double Grav);
        void render(sf::RenderTarget &target) override;
        void handle_input();
        sf::FloatRect bounds () const;
};