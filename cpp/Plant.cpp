#include "../hpp/Plant.hpp"

Plant::Plant(int _hp, int _price, int _cooldown)
{
    hp = _hp;
    price = _price;
    cooldown_time = _cooldown;
}

void Plant::render(RenderWindow &window)
{
    window.draw(sprite);
}

SunFlower::SunFlower(int _p_rate) : Plant(hp, price, cooldown_time)
{
    produce_rate = _p_rate;
    texture.loadFromFile(PICS_PATH + "sunflower.png");
    texture.setSmooth(true);
    sprite.setTexture(texture);
    sprite.scale(SUNFLOWER_SCALE, SUNFLOWER_SCALE);
}