#include "include.hpp"
#include "Plant.hpp"

#ifndef AttackerPlant_HPP
#define AttackerPlant_HPP

class AttackerPlant : public Plant
{
    private:
    int damage;
    int hit_rate;
    int speed;
    public:
    AttackerPlant(int _damage , int _hit_rate ,int _speed);

};

#endif