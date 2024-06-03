#include "Player.h"

Player::Player(double gravity, const sf::Vector2f& position)
    : Entity(gravity, position), move_speed(3.0f), dead{false}, using_jetpack{false}, score{0}
{
    // // // sprite.setPosition(position);
    sprite.setTexture(Texture_Manager::load("resources/images/player.png"));

    sprite.setOrigin(200.0, 200.0);
    sprite.setScale(0.15, 0.15);
   
}

void Player::update() 
{
    gravity += 0.4f;

    if (position.x + 10 > screen_width)
        position.x = -45;
    if (position.x < -45)
        position.x = screen_width-10;

    if (get_sprite().getPosition().y > screen_height)
    {
        set_death();
    }
    else if(get_sprite().getPosition().y <= screen_height / 2 && gravity < 0){
        ignore_gravity();
    }
    else if (using_jetpack) {
        ignore_gravity();
    }

    handle_input();
    position.y += gravity;
    sprite.setPosition(position);
}

void Player::handle_collision(std::unique_ptr<Object> &) 
{}

void Player::handle_input() 
{
    // Handle keyboard input for player movement
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) 
        position.x -= move_speed;
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) 
        position.x += move_speed;

    sprite.setPosition(position);
}

sf::Sprite Player::get_sprite() 
{
    return sprite;
}

double Player::get_gravity() const 
{
    return gravity;
}

void Player::set_gravity() 
{
    gravity = -10;
}

bool Player::is_dead() const
{
    return dead;
}

void Player::set_death() 
{
    dead = true;
}

void Player::ignore_gravity() 
{
    position.y -= gravity;
    sprite.setPosition(position);
}

bool Player::is_it_flying() 
{
    return using_jetpack;
}

void Player::set_it_flying() 
{
    using_jetpack = true;
}

void Player::take_it_down()  
{
    using_jetpack = false;
}

void Player::add_score(int count) {
    score += count;
}

int Player::get_score() {
    return score;
}