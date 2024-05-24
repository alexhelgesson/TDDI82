#ifndef MANAGER_H
#define MANAGER_H

#include <SFML/Graphics.hpp>
#include <string>
#include <memory>
#include <unordered_map>


template <typename T>
class Manager
{
    static std::unordered_map <std::string, std::shared_ptr<T>> resource_map;
public:
    static T& load (const std::string& file); 
};

using Texture_Manager = Manager<sf::Texture>;

#include "Manager.tcc"
#endif