#include "Entity.h"

Entity::Entity(double gravity, const sf::Vector2f& spawn_position)
    : Object{gravity, sprite, position}
{
    set_spawn(spawn_position);
}

void Entity::update() {
    position.y += gravity;
}

void Entity::render(sf::RenderTarget &target) {
    target.draw(sprite);
}