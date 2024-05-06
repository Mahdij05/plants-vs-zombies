#include "include.hpp"

#ifndef PLANTS_HPP
#define PLANTS_HPP

class Plant
{
public:
    Plant(int _hp, int _price, int _cooldown);
    void render(RenderWindow &window);
    void set_position(Vector2f pos);

protected:
    Vector2f position;
    Texture texture;
    Sprite sprite;
    int hp;
    int cost;
    int cooldown_time;
    float scale;
};

class SunFlower : public Plant
{
public:
    SunFlower(int _p_rate, int hp, int cost, int cooldown);
    int get_pr();

private:
    int produce_rate;
};

#endif