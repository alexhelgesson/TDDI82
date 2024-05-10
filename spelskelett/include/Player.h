#include "entity.h"
#include <SFML/Graphics.hpp>

#ifndef PLAYER_H
#define PLAYER_H


class Player : public Entity
{
    public:
        Player(float x, float y);
        movement(keyboard);
        void update();
        void render(sf::RenderTarget &target);
        sf::FloatRect Bounds() const;
    private:
        double jump;
        double gravity;


};

#endif