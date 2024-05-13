#include "include.hpp"
#include "Plant.hpp"
#include "AttackerPlant.hpp"
#include "Shot.hpp"

#ifndef PEASHOOTER_HPP
#define PEASHOOTER_HPP

class Peashooter : public AttackerPlant
{
public:
    Peashooter(int damage, int hit_rate, int speed, int hp);
    void shoot(vector<vector<Shot *>> &shots);

private:
};

class Snowpea : public AttackerPlant
{
public:
    Snowpea(int damage, int hit_rate, int speed, int hp);
    void shoot(vector<vector<Shot *>> &shots);

private:
};

#endif