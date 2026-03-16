#pragma once
#include "Game.h"
#include <chrono>
#include <thread>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <memory>


class Object 
{
protected:
    double gravity;
    sf::Sprite sprite; // Grafikobjektet
    sf::Vector2f position; // Objektets position
public:

    Object()
        : gravity(0.2), sprite(), position() {}


    Object(double gravity_in, sf::Vector2f const& position_in) 
        : gravity(gravity_in), sprite{}, position{position_in} {}

    virtual ~Object() = default; 

    // Virtuella funktioner som kan överskridas av härledda klasser
    virtual void update() = 0;

    virtual void handle_collision(std::unique_ptr<Object> & obj) = 0;

    void render(sf::RenderTarget &target)
    {
        target.draw(sprite);
    };

    sf::Sprite get_sprite() {return sprite;};

    virtual sf::FloatRect bounds()
    {
        return sprite.getGlobalBounds();
    };

    void set_position(const sf::Vector2f& position) 
    {
        // Sätter objektets position
        this->position = position;
        sprite.setPosition(position);
    };


};