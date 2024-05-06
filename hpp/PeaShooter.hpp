#include "include.hpp"
#include "Plant.hpp"
#include "AttaackerPlant.hpp"

#ifndef PEASHOOTER_HPP
#define PEASHOOTER_HPP

class PeaShooter : public AttackerPlant
{
public:
    PeaShooter();

private:
    bool have_snow_shot;
};

#endif