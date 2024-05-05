#include "include.hpp"

#ifndef PLANTS_HPP
#define PLANTS_HPP

class Plant
{
public:
    Plant(int _hp, int _cost, int _cooldown);

protected:
    Vector2f position;
    Texture texture;
    Sprite sprite;
    int hp;
    int price;
    int cooldown_time;
};

class SunFlower : public Plant
{
public:
    SunFlower(int _p_rate);

private:
    int produce_rate;
};

#endif