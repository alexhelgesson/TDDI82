#pragma once

#include <SFML/Graphics.hpp>
#include "State.h"
#include "constants.h"
class Menu_State: public State
{
public:
    Menu_State ();

    virtual void handle_event (sf::Event event) override;
    virtual void update () override;
    virtual void render (sf::RenderTarget & taget);
    virtual int get_next_state() override;
    bool should_kill(); 
    void kill_game();
    
private:

    /*
     * sf::Text is a drawable object representing a string.
     *
     * sf::Text can be drawn to any RenderTarget as long as
     * a font and a string is supplied.
     *
     * It works like a sf::Sprite but represents text instead
     * of an image.
     */
    bool play;
    sf::Sprite sprite;
    sf::Texture texture;
    sf::Texture play_b;
    sf::Texture quit_b;
    sf::RectangleShape Play_button;
    sf::RectangleShape Quit_button;


    /*
     * Flag to determine wheter or not the 'enter' key has been
     * pressed (see Menu_State.cpp for details).
     */
  
};