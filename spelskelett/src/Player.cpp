#include "Player.h"
#include <random>
#include <iostream>



Player::Player(float x, float y)
:   sprite{radius(rd)}, velocity{}
{
    float direction {angle(rd)};
    float speed     {length(rd)};

    velocity = sd::Vector2f{speed * cos (direction),
                            speed * sin (direction)};
    float sprite_size{sprite.getRadius()};
    sprite.setPosition{x,y};
    sprite.setOrigin{sprite_size / 2, sprite_size / 2};
}

void Player::update()
{
    sprite.move{velocity};
}

void Player::render(sf::RenderTarget &target)
{
    target.draw(sprite);
}

sf::FloatRect Player::bounds() const
{
    return sprite.getGlobalBounds();
}

Player::movement(keyboard)
{}