#include "../hpp/AttackerPlant.hpp"

AttackerPlant::AttackerPlant(int _damage, int _hit_rate, int _speed) : Plant(hp, cost, cooldown_time)
{
    damage = _damage;
    hit_rate = _hit_rate;
    speed = _speed;
}
