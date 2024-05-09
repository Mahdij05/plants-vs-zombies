#include "include.hpp"
#include "Plant.hpp"
#include "AttackerPlant.hpp"

#ifndef PEASHOOTER_HPP
#define PEASHOOTER_HPP

class Peashooter : public AttackerPlant
{
public:
    Peashooter();
    void shoot();
    
private:
};

#endif