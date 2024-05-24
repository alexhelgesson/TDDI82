//#include "Pause_State.h"
#include "Manager.h"
#include <string>
#include <stdexcept>
#include "../include/Pause_State.h"
#include <SFML/Graphics.hpp>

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
Pause_State :: Pause_State ()
        : background{},
        resume_b{}, menu_b{}, quit_to_des_b{}, 
        Resume_button{sf::Vector2f(button_width, button_height)},
        Menu_button{sf::Vector2f(button_width, button_height)}, 
        Quit_to_des_button{sf::Vector2f(button_width, button_height)},   
        play { false }, menu { false }
{
    background.setTexture(Texture_Manager::load("resources/images/start.png"));
    background.setScale(0.5, 0.5);
    background.setPosition(0, 0);

    resume_b.loadFromFile("resources/images/resume.png");
    menu_b.loadFromFile("resources/images/menu.png");
    quit_to_des_b.loadFromFile("resources/images/quit_to_des.png");

    Resume_button.setTexture(&resume_b);
    Menu_button.setTexture(&menu_b);
    Quit_to_des_button.setTexture(&quit_to_des_b);

    Resume_button.setOutlineThickness(1);
    Resume_button.setOutlineColor(sf::Color::White);
    Menu_button.setOutlineThickness(1);
    Menu_button.setOutlineColor(sf::Color::White);
    Quit_to_des_button.setOutlineThickness(1);
    Quit_to_des_button.setOutlineColor(sf::Color::White);
}

/*
 * check for the 'enter' key.
 *
 * If it has been pressed we want to change to a new state.
 */
void Pause_State :: handle_event (Event event)
{
    if ( event.type == Event::KeyPressed )
    {
        if ( event.key.code == Keyboard::Key::Escape )
            play = true;
        else if (event.key.code == Keyboard::Key::Return)
            menu = true;
    }
    else if (event.type == Event::MouseButtonPressed){
        if (Resume_button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))
            play = true;
        else if (Menu_button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))
            menu = true; 
        else if (Quit_to_des_button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))
            kill_game();
    }
}


void Pause_State :: update ()
{

}

void Pause_State :: render (RenderTarget & target)
{
    target.draw(background);

    Resume_button.setPosition(screen_width / 2, screen_height / 3);
    Resume_button.setOrigin(Menu_button.getSize().x / 2, Resume_button.getSize().y / 2);

    target.draw(Resume_button);

    Menu_button.setPosition(screen_width / 2, screen_height / 2.2);
    Menu_button.setOrigin(Menu_button.getSize().x / 2, Menu_button.getSize().y / 2);

    target.draw(Menu_button);

    Quit_to_des_button.setPosition(screen_width / 2, screen_height / 1.2);
    Quit_to_des_button.setOrigin(Quit_to_des_button.getSize().x / 2, Quit_to_des_button.getSize().y / 2);

    target.draw(Quit_to_des_button);
}

void Pause_State :: kill_game() {
    quit = true; 
}

bool Pause_State :: should_kill() {
    return quit;
}


/*
 * If return has been pressed we change to the GAME_STATE, otherwise
 * we stay in Pause_STATE
 */
int Pause_State :: get_next_state()
{
    if (play)
    {
        play = false;
        return GAME_STATE;
    }
    else if (menu) 
    {
        menu = false;
        return MENU_STATE;
    }
    else
    {
        return PAUSE_STATE;
    }
}
