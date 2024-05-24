#include "Player.h"
#include "constants.h"
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>

Player::Player(double gravity, const sf::Vector2f& position)
    : Entity(gravity, position), move_speed(3.0f), sprite{}
{
    sprite.setPosition(position);
    sprite.setTexture(Texture_Manager::load("resources/images/player.png"));

    sprite.setOrigin(200.0, 200.0);
    // Ändra storleken proportionellt, t.ex. halvera storleken
    sprite.setScale(0.15, 0.15);
   
}

void Player::update() {
    // Update the player's position and state
    gravity += 0.4f;

    // Allows the player to teleport from one side to the other
    if (position.x + 10 > screen_width)
        position.x = -45;
    if (position.x < -45)
        position.x = screen_width-10;

    handle_input();
    Entity::update(); // Call the base class update to apply gravity, etc.s
    sprite.setPosition(position);
    // Entity::update(); // Call the base class update to apply gravity, etc.s
}

void Player::render(sf::RenderTarget &target) {
    target.draw(sprite);
}

void Player::handle_input() 
{
    // Handle keyboard input for player movement
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) 
        position.x -= move_speed;
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) 
        position.x += move_speed;

    sprite.setPosition(position);
}

sf::Sprite Player::get_sprite() {
    return sprite;
}

double Player::get_gravity() {
    return gravity;
}

void Player::set_gravity() {
    gravity = -10;
}

sf::FloatRect Player::bounds() {
    return sprite.getGlobalBounds();
}

void Player::ignore_gravity() {
    position.y -= gravity;
    sprite.setPosition(position);
}