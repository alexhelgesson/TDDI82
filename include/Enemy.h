#pragma once
#include "Entity.h"
#include "Player.h"
#include "constants.h"
#include <SFML/Window/Keyboard.hpp>
#include <iostream>

class Player;
class Enemy : public Entity 
{
public:
    Enemy(double gravity, const sf::Vector2f& position, Player& player_in);
    ~Enemy() = default;

    void update() override;
    void handle_collision(std::unique_ptr<Object>& obj) override;
private:
    Player & player;
};