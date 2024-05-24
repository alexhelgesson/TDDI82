#include "../include/Menu_State.h"

#include "Manager.h"
#include <string>
#include <iostream>
#include "constants.h"

using namespace sf;

/*
 * Create the welcome message using the font given in
 * 'resources/fonts/font.ttf'.
 *
 * The first argument of the sf::Text constructor is what string
 * it should draw, the second argument is what font should be used
 * to draw the text and the final argument specifies the font-size
 * (in pixels) of the text.
 */
Menu_State :: Menu_State ()
        :   play { false }, sprite{}, texture{}, 
        play_b{}, quit_b{}, Play_button{sf::Vector2f(button_width, button_height)},
        Quit_button{sf::Vector2f(button_width, button_height)}
{
    sprite.setTexture(Texture_Manager::load("resources/images/start.png"));
    sprite.setScale(0.5, 0.5);
    sprite.setPosition(0, 0);

    play_b.loadFromFile("resources/images/play.png");
    quit_b.loadFromFile("resources/images/quit.png");

    Play_button.setTexture(&play_b);
    Quit_button.setTexture(&quit_b);

    Play_button.setOutlineThickness(1);
    Play_button.setOutlineColor(sf::Color::White);
    Quit_button.setOutlineThickness(1);
    Quit_button.setOutlineColor(sf::Color::White);
}

/*
 * check for the 'enter' key.
 *
 * If it has been pressed we want to change to a new state.
 */
void Menu_State :: handle_event (Event event)
{
    if (event.type == Event::MouseButtonReleased)
    {
        if (event.mouseButton.button == Mouse::Button::Left)
        { 
            if (Play_button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))
            {
                play = true;
            }else if (Quit_button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)){
                kill_game(); 
            }
        }
    }
    else if ( event.type == Event::KeyPressed )
    {
        if ( event.key.code == Keyboard::Key::Return )
            play = true;
    }
}

void Menu_State :: update ()
{

}

void Menu_State :: kill_game() {
    quit = true; 
}

bool Menu_State :: should_kill() {
    return quit;
}


void Menu_State :: render (RenderTarget & target)
{
    target.draw (sprite);

    Play_button.setPosition(screen_width / 2, screen_height / 3);
    Play_button.setOrigin(Play_button.getSize().x / 2, Play_button.getSize().y / 2);

    target.draw(Play_button);

    Quit_button.setPosition(screen_width / 2, screen_height / 1.5);
    Quit_button.setOrigin(Quit_button.getSize().x / 2, Quit_button.getSize().y / 2);

    target.draw(Quit_button);

}

/*
 * If return has been pressed we change to the GAME_STATE, otherwise
 * we stay in MENU_STATE
 */
int Menu_State :: get_next_state()
{
    if (play)
    {
        play = false;
        return GAME_STATE;
    }
    else
    {
        return MENU_STATE;
    }
}