#include "Plant.hpp"

#ifndef SUNFLOWER_HPP
#define SUNFLOWER_HPP

class Sunflower : public Plant
{
public:
    Sunflower(int _p_rate, int hp, int cost, int cooldown);
    int get_pr();

private:
    int produce_rate;
};

#endif