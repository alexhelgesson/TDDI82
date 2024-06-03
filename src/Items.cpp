#include "Items.h"
#include "Manager.h"

Platform::Platform(sf::Vector2f position, Player & player)
        :   Item{1.0, position, player}
{
    sprite.setTexture(Texture_Manager::load("resources/images/plat.png"));
    // sprite.setPosition(position);
    sprite.setScale(0.1, 0.1);
}


void Platform::update()
{
    // move the sprite according to the velocity
    double Grav {player.get_gravity()};
    gravity = (Grav > 0) ? 0 : -Grav;
    position.y += gravity;
    sprite.setPosition(position);
}


sf::Vector2f Platform::getPos() const 
{
    return sprite.getPosition();
}



void Platform::handle_collision(std::unique_ptr<Object> & obj)
{
    auto player_in = dynamic_cast<Player*>(obj.get());
    
    if(player_in != nullptr)
    {
        if (!player.is_it_flying() && player.get_gravity() > 0) {
            player.set_gravity();
            player.add_score(50);
        }
            
    }
    
}

/*========================================JETPACK========================================*/
Jetpack::Jetpack(sf::Vector2f position, Player& player)
        :   Item{1.0, position, player}, ignore{false}, count{0}
{
    sprite.setTexture(Texture_Manager::load("resources/images/jetpack.png"));
    sprite.setScale(0.5, 0.5);
}

void Jetpack::update ()
{
    double Grav {player.get_gravity()};

    if (!player.is_it_flying()) {
        gravity = (Grav > 0) ? 0 : -Grav;
        position.y += gravity;
        sprite.setPosition(position);
    }
    else {
        counter();
        player.set_gravity();
        sprite.setPosition(player.get_sprite().getPosition());
    }
}

sf::Vector2f Jetpack::getPos() const 
{
    return sprite.getPosition();
}


void Jetpack::counter() 
{
    if (count == 0)
        count = 100;

    --count;

    if (count <= 0) {
        player.take_it_down();
        player.set_gravity();
        set_ignore(true);
    }
}

void Jetpack::set_ignore(bool boolean) 
{
    ignore = boolean;
}

bool Jetpack::should_ignore() const 
{
    return ignore;
}

void Jetpack::handle_collision(std::unique_ptr<Object> & obj)
{
    auto player_in = dynamic_cast<Player*>(obj.get());
    
    if(player_in != nullptr)
        if(!should_ignore()) {
            player.set_it_flying();
            player.add_score(1);
        }
}