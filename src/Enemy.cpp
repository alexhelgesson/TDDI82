#include "Enemy.h"

Enemy::Enemy(double gravity, const sf::Vector2f& position, Player & player_in)
            : Entity(gravity, position), player{player_in}
{
    sprite.setTexture(Texture_Manager::load("resources/images/enemy.png"));
    sprite.setScale(0.05, 0.05);
    sprite.setOrigin(200.0, 200.0);
}

void Enemy::update() 
{
    double Grav {player.get_gravity()};
    gravity = (Grav > 0) ? 0 : -Grav * 1;
    position.y += gravity;
    sprite.setPosition(position);
}

void Enemy::handle_collision(std::unique_ptr<Object> & obj)  
{   
    auto player_in = dynamic_cast<Player*>(obj.get());
    if(player_in != nullptr)
    {
        if (!player.is_it_flying())
            player.set_death();
    }
        
}