#include "Game_State.h"

using namespace sf;

Game_State::Game_State()
    :  end_game{}, is_paused{}, 
    text{}, font{}, background_sprite{Texture_Manager::load("resources/images/bck.png")},
    objects{}
{
    // Ladda font
    if ( !font.loadFromFile ("resources/fonts/font.ttf") )
        throw std::invalid_argument ("Unable to load font");
    else {
        text = sf::Text{"0", font, 32 };
        text.setColor(sf::Color::Black);
        text.setPosition (10, 0);
    }

        auto player    = std::make_unique<Player>(0.2, sf::Vector2f(screen_width / 2 , 300));
        auto platform1 = std::make_unique<Platform> (sf::Vector2f{screen_width / 2, 0 + (screen_height - 50)}, *player);
        auto platform2 = std::make_unique<Platform> (sf::Vector2f{screen_width / 2, 0 + (screen_height / 2)}, *player);
        auto platform3 = std::make_unique<Platform> (sf::Vector2f{screen_width / 2, 0 + (screen_height / 4)}, *player);
        auto jetpack   = std::make_unique<Jetpack> (sf::Vector2f{static_cast<float>(rand() % static_cast<int>(screen_width - 50)), 0.0}, *player);
        auto enemy     = std::make_unique<Enemy> (5.0, sf::Vector2f{screen_width, 350}, *player);

        objects.push_back(std::move(platform1));
        objects.push_back(std::move(platform2));
        objects.push_back(std::move(platform3));
        objects.push_back(std::move(jetpack));
        objects.push_back(std::move(enemy));
        objects.push_back(std::move(player));
    }

void Game_State :: handle_event (Event event)
{
    if ( event.type == Event::KeyPressed)
    {
        if ( event.key.code == Keyboard::Key::Escape )
            is_paused = true;
    }
}

void Game_State :: update ()
{

    for(auto& obj1 : objects)
    {
        if(obj1 != nullptr)
        {
            obj1->update();
        }
        
        auto player = dynamic_cast<Player*>(obj1.get());
        
        if (player != nullptr) 
            if (player->is_dead())
            {
                end_game = true;
            }
    }

    check_collision();
    replaceItems();
    check_score(); 
}

void Game_State :: render (RenderTarget &target)
{
    target.draw(background_sprite);

    for(auto& obj1 : objects)
        obj1->render(target);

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
    for(auto& obj1 : objects)
    {
            for(auto& obj2 : objects)
                if (obj2->bounds().intersects(obj1->bounds()))
                    obj2->handle_collision(obj1); 
    }
}

void Game_State::check_score() 
{
    for(auto& obj1 : objects)
    {
        auto player = dynamic_cast<Player*>(obj1.get());

        if(player != nullptr)
            text.setString(std::to_string(player->get_score()));

    }
}


void Game_State :: replaceItems()
{
    for(auto& obj1 : objects)
    {
        auto platform = dynamic_cast<Platform*>(obj1.get());

        if(platform != nullptr)
        {
            FloatRect screen { 0, 0, screen_width, screen_height };
            if ( !screen.intersects (platform->bounds () ))
            platform->set_position(sf::Vector2f(static_cast<float>(rand() % static_cast<int>(screen_width - 50)), 0.0));
        }
        
    }

    for(auto& obj1 : objects)
    {
        auto enemy = dynamic_cast<Enemy*>(obj1.get());
        
        if(enemy != nullptr)
        {
            for(auto& obj2 : objects)
            {    
                auto jetpack = dynamic_cast<Jetpack*>(obj2.get());
                

                FloatRect screen { 0, 0, screen_width, screen_height };
                if ( !screen.intersects (enemy->bounds () )) 
                {
                    
                    enemy->set_position(sf::Vector2f(static_cast<float>(rand() % static_cast<int>(screen_width - 50)), 0.0));
                    
                    if (static_cast<int>(rand() % static_cast<int>(10)) == 1 && jetpack != nullptr) 
                    {
                        jetpack->set_position(sf::Vector2f(static_cast<float>(rand() % static_cast<int>(screen_width - 50)), -30.0));
                        jetpack->set_ignore(false);
                    }
                    
                }
            }
        }
    }

}