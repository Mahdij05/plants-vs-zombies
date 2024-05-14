#include "../hpp/Sunflower.hpp"
Sunflower:: Sunflower(int _p_rate,int hp) : Plant(hp)
{
    produce_rate = _p_rate;
    texture.loadFromFile(PICS_PATH + "sunflower.png");
    texture.setSmooth(true);
    sprite.setTexture(texture);
}

int Sunflower::get_pr()
{
    return produce_rate;
}