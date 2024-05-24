#include "Enemy.h"
#include "constants.h"
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>


Enemy::Enemy(double gravity, const sf::Vector2f& position)
            : Entity(gravity, position)
{
    sprite.setTexture(Texture_Manager::load("resources/images/enemy.png"));
    sprite.setScale(0.05, 0.05);
    sprite.setOrigin(200.0, 200.0);
}

void Enemy::update(double Grav) {
    // Update the player's position and state
    gravity = (Grav > 0) ? 0 : -Grav * 1;
    Entity::update(); // Call the base class update to apply gravity, etc.s
    sprite.setPosition(position);
}

void Enemy::render(sf::RenderTarget &target) {
    target.draw(sprite);
}

sf::FloatRect Enemy::bounds () const
{
    // get the hitbox of the sprite
    sf::FloatRect bound = sprite.getGlobalBounds ();
    bound.width -= 15;
    bound.height -= 5;
    return bound;
}