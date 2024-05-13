#include "../hpp/AttackerPlant.hpp"

AttackerPlant::AttackerPlant(int _damage, int _hit_rate, int _speed, int hp) : Plant(hp, cooldown_time)
{
    damage = _damage;
    hit_rate = _hit_rate;
    speed = _speed;
}

void AttackerPlant::update(vector<vector<Shot *>> &shots)
{
    if (passed_time % hit_rate == 0 && passed_time != 0)
    {
        shoot(shots);
        passed_time = 0;
    }
}