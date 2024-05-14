#include "../hpp/AttackerPlant.hpp"

AttackerPlant::AttackerPlant(int _damage, int _hit_rate, int _speed, int hp) : Plant(hp, cooldown_time)
{
    is_shot_loaded = false;
    damage = _damage;
    hit_rate = _hit_rate;
    passed_time = hit_rate;
    speed = _speed;
}

void AttackerPlant::update(vector<vector<Shot *>> &shots)
{
    cout << passed_time << endl;
    if ((passed_time % hit_rate == 0 && passed_time != 0) || is_shot_loaded)
    {
        shoot(shots);
        passed_time = 0;
        is_shot_loaded = false;
    }
}

void AttackerPlant::reload_shots()
{
    is_shot_loaded = true;
}