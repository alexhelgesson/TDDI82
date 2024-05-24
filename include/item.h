
#ifndef ITEM_H
#define ITEM_H

// #include "Object.h"
#include <chrono>
#include <thread>
#include <iostream>

#include "Game.h"

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class AABB
{
    public:
        AABB(float &xMin, float &xMax, float &yMin, float &yMax);
        float xMin, xMax, yMin, yMax;
        bool intersect(const AABB &other);

    private:

};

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



class Item : public Object
{
public:
    using Object::Object;
    
    Item() = default;

    Item(double gravity, sf::Sprite  sprite, sf::Vector2f const& position) 
        :  Object{gravity, sprite, position} {}


    // Item(double gravity, sf::Sprite  sprite, sf::Vector2f const& position) 
    //     :  Object{gravity, sprite, position}, itemAcc(itemAcc) {}

    void update() {
        position.y += gravity;
    };

};


class Platform : public Item 
{
public: 
    
    Platform(sf::Vector2f position);
    void update (double grav);

    void render (sf::RenderTarget &target);
    sf::FloatRect bounds () const;


    sf::Vector2f getPos() const;

    sf::Sprite get_sprite();

    private:
    sf::Sprite plat_sprite;
};



// class Jetpack : public Item {

//     public:
//     float jetpackSpeedBuff = 3.0;       //hur mycket buff av jetpack
//     int  jetackBuffTime = 4;            //hur länge det blir buff
//     int jetpackSpawnTime = 30;

//     sf::Vector2f jetpackSpawnPos ();
//     sf::Clock jetpackTimer;
//     sf::Time elapsed;

//     void set_spawn(const sf::Vector2f& jetpackSpawnPos) override
//     {

//         while(true){
//             elapsed = jetpackTimer.getElapsedTime();

//             if (elapsed.asSeconds() >= jetpackSpawnTime) {
//                 //spawna här
//                 spawnPos.x static_cast<float>(rand() % static_cast<int>(screen_width - 50)) + 25;
//                 spawnPos.y static_cast<float>(rand() % static_cast<int>(screen_height * 0.3));

//                 jetpackTimer.restart();
//             }
//         }
//     };

   
//     bool collision (AABB& player, AABB& jetpack);
//                                                             //kanske borde ha denna som standard collision, den borde väll krocka från alla håll. 
//                                                         // sen köra en override på platfrom som tar bort ett argument så att player kan komma underifrån                                       
    
// private:

//     double moveSpeed_inc(double moveSpeed) override 
//     {
//         const int loopDurationSeconds = jetpackBuffTime; // hur lång loopen är
//         double originalmoveSpeed = moveSpeed; //sparar moveSpeed som den var innan jetpack

//         auto startTime = std::chrono::steady_clock::now();
//         auto endTime = startTime + std::chrono::seconds(loopDurationSeconds);

//     while (std::chrono::steady_clock::now() < endTime) {
//         moveSpeed = originalmoveSpeed * jetpackSpeedBuff;                 //ökar moveSpeed under de 4 sekunder loopen går
//         }
//         moveSpeed = originalmoveSpeed;                                    //återställer moveSpeed till det den var innan loopen
//         return moveSpeed;

//     }

// };


#endif