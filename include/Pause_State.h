#pragma once

#include <SFML/Graphics.hpp>
#include "State.h"
#include "constants.h"

class Pause_State: public State
{
public:
    Pause_State ();
    ~Pause_State () = default;
    virtual void handle_event (sf::Event event) override;
    virtual void update () override;
    virtual void render (sf::RenderTarget & taget) override;
    virtual int get_next_state() override;
    void kill_game();
    bool should_kill();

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

    sf::Sprite background;
    sf::Texture resume_b;
    sf::Texture menu_b;
    sf::Texture quit_to_des_b;
    sf::RectangleShape Resume_button;
    sf::RectangleShape Menu_button;
    sf::RectangleShape Quit_to_des_button;

    /*
     * Flag to determine wheter or not the 'enter' key has been
     * pressed (see Menu_State.cpp for details).
     */

    bool play;
    bool menu;
  
};
