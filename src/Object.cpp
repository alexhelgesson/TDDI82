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


Jetpack::Jetpack(sf::Vector2f position)
        :   Item{1.0, jet_sprite, position}, jet_sprite{Texture_Manager::load("resources/images/jetpack.png")}
{
    // plat_sprite.setPosition(position);
    jet_sprite.setScale(0.5, 0.5);
}

void Jetpack::update (double Grav)
{
    // move the sprite according to the velocity
    // if (player.get_position().y >  some y)
    if (!get_is_used()) {
    gravity = (Grav > 0) ? 0 : -Grav;
    Item::update();
    jet_sprite.setPosition(position);
    }
    else {
        gravity = 0;
        jet_sprite.setPosition(position.x, position.y + 100);

    }
    // sprite.move (velocity);
    //std::cout << "Platform pos: " << position.x << " and " << position.y << std::endl;
}

void Jetpack::render (sf::RenderTarget &target)
{
    // draw the sprite
    target.draw(jet_sprite);
}

sf::FloatRect Jetpack::bounds () const
{
    // get the hitbox of the sprite
    return jet_sprite.getGlobalBounds ();
}

sf::Vector2f Jetpack::getPos() const 
{
    return jet_sprite.getPosition();
}

sf::Sprite Jetpack::get_sprite() {
    return jet_sprite;
}

bool Jetpack::get_is_used() {
    return is_used;
}

void Jetpack::set_is_used() {
    is_used = true;
}

void Jetpack::remove_is_used() {
    is_used = false;
}

void Jetpack::counter() {
    if (get_is_used() && count == 0)
        count = 100;

    --count; 
    if (count == 0)
        remove_is_used();
}

void Jetpack::set_ignore(bool boolean) {
    ignore = boolean;
}

bool Jetpack::should_ignore() {
    return ignore;
}