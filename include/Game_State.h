#pragma once
#include "State.h"
#include "item.h"
// #include "Object.h"
#include "Player.h"
#include "SFML/Graphics.hpp"
#include "Enemy.h"

#include <vector>

/*
 * This class represents the "game".
 *
 * It is a simple program where a ball appears wherever
 * the user has clicked with the mouse. This ball
 * is assigned a random velocity and will begin moving
 * according to that velocity.
 *
 * This class serves as an example of a state, but also
 * of how the various functions of the State class can
 * be used to get moving objects in the game.
 *
 * It also demonstrates how to remove objects from
 * the game in a safe way, as to avoid memory leaks.
 */
class Game_State : public State
{
public:

    Game_State ();

    void handle_event (sf::Event event) override;
    void update () override;
    void render (sf::RenderTarget & target) override;
    virtual int get_next_state() override;
    void check_collision();
    bool should_kill(); 
    void kill_game();
    void add_score();

private:
    Player player;
    bool end_game;
    bool is_paused;
    sf::Text text;
    sf::Font font;
    int score;
    sf::Sprite background_sprite; // sprite för bakgrunden

    /*
     * Remove all balls which are no longer visible on the
     * screen.
     */
    void cleanup ();


    /*
     * A collection which contains all balls that are currently
     * visible on the screen (see Ball.h).
     */
    std::vector<Platform> platforms;
    std::vector<Enemy> enemies;
    Jetpack jetpack;
};