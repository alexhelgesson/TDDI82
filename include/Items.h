#pragma once

#include "Game.h"
#include "object.h"
#include "Player.h"
#include <chrono>
#include <thread>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class Player;

class Item : public Object
{
public:
    Item() = default;

    Item(double gravity, sf::Vector2f const& position, Player & player_in) 
        :  Object{gravity, position}, player{player_in}{}

    virtual ~Item() = default;

    virtual void update() = 0;
    virtual void handle_collision(std::unique_ptr<Object>  & obj) = 0;
protected:
    Player & player;
};


class Platform : public Item 
{
public: 
    
    Platform(sf::Vector2f position, Player & player_in);
    ~Platform() = default;
 
    void update () override;
    void handle_collision(std::unique_ptr<Object> & obj) override; 


    sf::Vector2f getPos() const;
};

class Jetpack : public Item 
{
public: 
    
    Jetpack(sf::Vector2f position, Player & player_in);
    ~Jetpack() = default; 

    void update () override;
    void handle_collision(std::unique_ptr<Object> & obj) override;

    sf::Vector2f getPos() const;

    void set_ignore(bool boolean);

    bool should_ignore() const;

    void counter();

private:
    bool ignore;
    int count;
};