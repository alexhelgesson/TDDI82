#pragma once

#include "Game_State.h"
#include "Entity.h"
#include "constants.h"

#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>

class Player : public Entity 
{
private:
    double move_speed;
    bool dead;
    bool using_jetpack;
    int score;
public:
    Player(double gravity, const sf::Vector2f& position);
    ~Player() = default;

    void update() override;
    void handle_collision(std::unique_ptr<Object> &) override;
    void handle_input();
    sf::Sprite get_sprite();
    void set_gravity();
    void set_death();
    bool is_dead() const;
    double get_gravity() const;
    void ignore_gravity();
    bool is_it_flying(); //Return false
    void set_it_flying(); //using_jetpack = true
    void take_it_down(); //using_jetpack = false
    void add_score(int count);
    int get_score();
};