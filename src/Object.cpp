#include "item.h"
#include "Manager.h"


// Platform::Platform(sf::Vector2f position)
//         : Item{gravity, sprite, position}, plat_sprite{Texture_Manager::load("resources/images/plat.png")}
// {
Platform::Platform(sf::Vector2f position)
        :   Item{1.0, plat_sprite, position}, plat_sprite{Texture_Manager::load("resources/images/plat.png")}
{
    // plat_sprite.setPosition(position);
    plat_sprite.setScale(0.1, 0.1);
}

void Platform::update (double Grav)
{
    // move the sprite according to the velocity
    // if (player.get_position().y >  some y)
    gravity = (Grav > 0) ? 0 : -Grav;
    Item::update();
    plat_sprite.setPosition(position);
    // sprite.move (velocity);
    //std::cout << "Platform pos: " << position.x << " and " << position.y << std::endl;
}

void Platform::render (sf::RenderTarget &target)
{
    // draw the sprite
    target.draw(plat_sprite);
}

sf::FloatRect Platform::bounds () const
{
    // get the hitbox of the sprite
    return plat_sprite.getGlobalBounds ();
}


sf::Vector2f Platform::getPos() const 
{
    return plat_sprite.getPosition();
}

sf::Sprite Platform::get_sprite() {
    return plat_sprite;
}