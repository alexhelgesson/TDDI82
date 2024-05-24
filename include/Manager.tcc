#include "Manager.h"
#include <string>
#include <iostream>

template <typename T>
T& Manager<T>::load (const std::string & file)
{
    auto it{resource_map.find(file) };
    if (it == resource_map.end())
    {
        std::shared_ptr<T> tmp { std::make_shared<T> () };
        if ( !tmp -> loadFromFile(file))
	        std::cerr << "Couldn't load file " + file;
        else
            std::cout << "Succefully loaded the file " + file << std::endl;
        it = resource_map.insert(std::make_pair(file, std::move(tmp))).first;
    } 
    return *(it->second);
}

template <typename T>
std::unordered_map<std::string, std::shared_ptr<T>> Manager<T>::resource_map{};


