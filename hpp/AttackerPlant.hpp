#include "include.hpp"
#include "Plant.hpp"
#include "Shot.hpp"

#ifndef ATTACKERPLANT_HPP
#define ATTACKERPLANT_HPP

class AttackerPlant : public Plant
{
public:
    AttackerPlant(int _damage, int _hit_rate, int _speed);
    virtual void shoot(vector<Shot *> &shots) = 0;
    void update(vector<Shot *> &shots);

protected:
    int damage;
    int hit_rate;
    int speed;
};
#endif