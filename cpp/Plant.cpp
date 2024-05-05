#include "../hpp/Plant.hpp"

Plant::Plant(int _hp, int _cost, int _cooldown)
{
    hp = _hp;
    cost = _cost;
    cooldown_time = _cooldown;
}

AttackerPlant::AttackerPlant(int _damage, int _hit_rate, int _speed) : Plant(hp,cost, cooldown_time)
{
    damage=_damage;
    hit_rate=_hit_rate;
    speed=_speed;
}

SunFlower:: SunFlower(int _p_rate) : Plant(hp,cost, cooldown_time)
{
    produce_rate=_p_rate;
}