#include "include.hpp"
#include "Plant.hpp"

#ifndef ATTACKERPLANT_HPP
#define ATTACKERPLANT_HPP

class AttackerPlant : public Plant
{
public:
    AttackerPlant(int _damage, int _hit_rate, int _speed);
    virtual void shoot(Vector2f projectile_starting_pos);
    void update();

protected:
    int damage;
    int hit_rate;
    int speed;
};
#endif