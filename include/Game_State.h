#pragma once

#include "State.h"
#include "Player.h"
#include "Enemy.h"
#include "Items.h"
#include "constants.h"  

#include <SFML/Graphics.hpp>
#include <random>
#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <memory>

/*
 * This class represents the "game".
 */
class Game_State : public State
{
public:

    Game_State ();
    ~Game_State () = default;

    void handle_event (sf::Event event) override;
    void update () override;
    void render (sf::RenderTarget & target) override;
    virtual int get_next_state() override;
    void check_collision();
    void check_score();

    void kill_game() override {};
    bool should_kill() override {return false;};

private:
    bool end_game;
    bool is_paused;
    sf::Text text;
    sf::Font font;
    sf::Sprite background_sprite; 
    std::vector<std::unique_ptr<Object>> objects;

    /*
     * Replacee the enemy and platforms when they go out of 
     * the screen.
     */
    void replaceItems();
};