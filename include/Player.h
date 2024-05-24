#pragma once

#include "Entity.h"

class Player : public Entity 
{
public:
    Player(double gravity, const sf::Vector2f& position);
    virtual ~Player() = default;
    void update() override;
    void render(sf::RenderTarget &target) override;
    void handle_input();
    sf::Sprite get_sprite();
    void set_gravity();
    double get_gravity();
    void ignore_gravity();
    sf::FloatRect bounds();
private:
    double move_speed;
    sf::Sprite sprite;
    // double gravity;
};