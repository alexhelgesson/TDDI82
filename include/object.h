#pragma once

#include <chrono>
#include <thread>
#include <iostream>

#include "Game.h"

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class Object 
{

protected:
    double gravity;
    sf::Sprite sprite; // Grafikobjektet
    sf::Vector2f position; // Objektets position

public:
    Object()
        : gravity(0.2), sprite(), position()
    {}

    Object(double gravity, sf::Sprite sprite, sf::Vector2f const& position) 
    : gravity(gravity), sprite{sprite}, position{position}
    {}

    virtual ~Object() = default;

    // Virtuella funktioner som kan överskridas av härledda klasser
    virtual void update() = 0;

    virtual void render(sf::RenderTarget &target)
    {
        target.draw(sprite);
    };


    // Funktionsdeklarationer för kollision och positionering
    sf::FloatRect get_hitbox() const {
        // Returnerar objektets hitbox
        return sprite.getGlobalBounds();
    };

    void set_spawn(const sf::Vector2f& position) {
        // Sätter objektets spawnpunkt
        this->position = position;
        sprite.setPosition(position);
    };

    sf::Vector2f get_spawn() const {
        // Returnerar objektets spawnpunkt
        return position;
    };

    void set_position(const sf::Vector2f& position) {
        // Sätter objektets position
        this->position = position;
        sprite.setPosition(position);
    };


};