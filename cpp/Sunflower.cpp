#include "../hpp/Sunflower.hpp"

Sunflower::Sunflower(int _p_rate, int hp, int cost, int cooldown) : Plant(hp, cost, cooldown_time)
{
    produce_rate = _p_rate;
    texture.loadFromFile(PICS_PATH + "sunflower.png");
    texture.setSmooth(true);
    sprite.setTexture(texture);
    sprite.scale(SUNFLOWER_SCALE, SUNFLOWER_SCALE);
}

int Sunflower::get_pr()
{
    return produce_rate;
}