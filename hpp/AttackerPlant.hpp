#include "include.hpp"
#include "Plant.hpp"
#include "Shot.hpp"

#ifndef ATTACKERPLANT_HPP
#define ATTACKERPLANT_HPP

class AttackerPlant : public Plant
{
public:
    AttackerPlant(int _damage, int _hit_rate, int _speed, int hp);
    virtual void shoot(vector<vector<Shot *>> &shots) = 0;
    void update(vector<vector<Shot *>> &shots);
    void reload_shots();

protected:
    int damage;
    int hit_rate;
    int speed;
    bool is_shot_loaded;
};
#endif