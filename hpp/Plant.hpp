#include "include.hpp"

#ifndef PLANTS_HPP
#define PLANTS_HPP

class Plant
{
protected:
    Vector2f position;
    int hp;
    int cost;
    int cooldown_time;
    Texture texture;
    Sprite sprite;
public:
    Plant(int _hp , int _cost , int _cooldown);

};

class AttackerPlant : public Plant
{
    private:
    int damage;
    int hit_rate;
    int speed;
    public:
    AttackerPlant(int _damage , int _hit_rate ,int _speed);

};
class SunFlower : public Plant 
{
    private:
    int produce_rate;


    public:
    SunFlower(int _p_rate);
};

#endif