#include "../hpp/Sunflower.hpp"
Sunflower::Sunflower(int _p_rate, int hp) : Plant(hp)
{
    produce_rate = _p_rate;
    texture.loadFromFile(PICS_PATH + "sunflower.png");
    texture.setSmooth(true);
    sprite.setTexture(texture);
    passed_time = 0;
}

int Sunflower::get_pr()
{
    return produce_rate;
}

bool Sunflower::has_new_sun()
{
    if (passed_time % produce_rate == 0 && passed_time != 0)
    {
        passed_time = 0;
        return true;
    }
    else
        return false;
}

Vector2f Sunflower::get_position()
{
    return sprite.getPosition();
}