#include "Game_State.h"
#include "constants.h"
#include <random>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <chrono>
#include <thread>

using namespace sf;

//Vet att vi behöver fixa container för alla Objects men vi hann inte det riktigt haha, får ta det på kompleteringen
Game_State::Game_State()
    : player(0.2, sf::Vector2f(screen_width / 2, 340)), end_game{}, is_paused{}, 
    text{}, font{}, score{}, background_sprite{Texture_Manager::load("resources/images/bck.png")},
    platforms{}, enemies{}, jetpack{sf::Vector2f(static_cast<float>(rand() % static_cast<int>(screen_width - 50)), 0.0)}
    
{
    // Ladda bakgrundstexturen
    if ( !font.loadFromFile ("resources/fonts/font.ttf") )
        throw std::invalid_argument ("Unable to load font");
    else {
        text = sf::Text{"0", font, 32 };
        text.setColor(sf::Color::Black);
        text.setPosition (10, 0);
    }
    // Ladda bakgrundstexturen

        platforms.push_back(Platform{sf::Vector2f{screen_width / 2, 0 + (screen_height - 50)}});
        platforms.push_back(Platform{sf::Vector2f{screen_width / 2, 0 + (screen_height / 2)}});
        platforms.push_back(Platform{sf::Vector2f{screen_width / 2, 0 + (screen_height / 4)}});
        enemies.push_back(Enemy{5.0, sf::Vector2f{screen_width, 350}});
        // enemies.push_back(Enemy{5.0, sf::Vector2f{screen_width, 250}});
        // enemies.push_back(Enemy{5.0, sf::Vector2f{screen_width, 150}});
}

/*
 * Check for mouse button presses.
 *
 * If a mouse button press is detected, when that
 * mouse button is release we add a new platform to
 * the screen at the mouse's location.
 *
 * This demonstrates how we can integrate the mouse
 * into our project.
 */


void Game_State :: handle_event (Event event)
{
    if ( event.type == Event::KeyPressed)
    {
        if ( event.key.code == Keyboard::Key::Escape )
            is_paused = true;
        if (!jetpack.get_is_used())
            player.handle_input();
    }
}

void Game_State :: update ()
{

    for ( auto & platform :  platforms ) {
        platform.update(player.get_gravity()); //funkar
    }
    
    for ( auto & enemy :  enemies ) {
        enemy.update(player.get_gravity());
    }

    player.update();
    jetpack.update(player.get_gravity());

    cleanup();
    check_collision();
}

void Game_State :: render (RenderTarget &target)
{
    target.draw(background_sprite);
    // Let each platform render itself onto the
    // supplied RenderTarget
    // for ( auto & platform : platforms )
    //     platform.render (target);
    for ( auto & platform : platforms )
        platform.render (target);

    for ( auto & enemy : enemies )
        enemy.render (target);
    
    jetpack.render(target);

    player.render(target);

    target.draw(text);
}

/*
 * If return was pressed, we jump back to MENU_STATE,
 * otherwise we stay in this state GAME_STATE
 */
int Game_State :: get_next_state()
{
     if (end_game) {
         is_paused = false;
         end_game = false;
         return MENU_STATE;
    }
    else if (is_paused) {
        is_paused = false;
        end_game = false;
        return PAUSE_STATE;
    }
    else
        return GAME_STATE;
}

void Game_State :: check_collision() {
    if (!jetpack.get_is_used()) {
        for (auto& platform : platforms) {
            if ((platform.get_sprite().getGlobalBounds().contains(player.get_sprite().getPosition().x + 20, player.get_sprite().getPosition().y + 30) 
            ||  platform.get_sprite().getGlobalBounds().contains(player.get_sprite().getPosition().x - 20, player.get_sprite().getPosition().y + 30))
            && player.get_gravity() > 0 ){ 
                player.set_gravity();
                add_score();
            }
        }
        for (auto& enemy : enemies)
            if (enemy.bounds().intersects(player.bounds()))
                end_game = true;

        if (player.get_sprite().getPosition().y <= (screen_height / 2) - 50 && player.get_gravity() < 0)
            player.ignore_gravity();

        if (jetpack.bounds().intersects(player.bounds()) && !jetpack.should_ignore()) {
            jetpack.set_is_used();
            jetpack.set_ignore(true);
        }
        else if (player.get_sprite().getPosition().y > screen_height)
            end_game = true;
    }
    else {
        player.set_gravity();
        player.ignore_gravity();
        jetpack.counter();
    }
}

void Game_State :: kill_game() {
    quit = true; 
}

bool Game_State :: should_kill() {
    return quit;
}

void Game_State::add_score() {
    score++;

    text.setString(std::to_string(score));
}


void Game_State :: cleanup ()
{
    for ( int i = 0; i < int(platforms.size()); i++ )
    {
        FloatRect screen { 0, 0, screen_width, screen_height };
        if ( !screen.intersects (platforms[i].bounds () ))
            platforms[i].set_position(sf::Vector2f(static_cast<float>(rand() % static_cast<int>(screen_width - 50)), -30.0));
    }   
    for ( int i = 0; i < int(enemies.size()); i++ )
    {
        FloatRect screen { 0, 0, screen_width, screen_height };
        if ( !screen.intersects (enemies[i].bounds () )) {
            //int selected_plat = static_cast<float>(rand() % static_cast<int>(3)); //platformars origin är fortfarande på vänster sida...
            enemies[i].set_position(sf::Vector2f(static_cast<float>(rand() % static_cast<int>(screen_width - 50)), 0.0));
            if (static_cast<int>(rand() % static_cast<int>(10)) == 1 && !jetpack.get_is_used()) {
                jetpack.set_position(sf::Vector2f(static_cast<float>(rand() % static_cast<int>(screen_width - 50)), -30.0));
                jetpack.set_ignore(false);
            }
            //enemies[i].set_position(sf::Vector2f(platforms[selected_plat].getPos().x + static_cast<float>(rand() % static_cast<int>(32)), platforms[selected_plat].getPos().y - static_cast<float>(rand() % static_cast<int>(50))));
            //Om man vill att enemy ska på en pos beroende på plattform

        }
    }
}
