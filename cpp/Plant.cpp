#include "../hpp/Plant.hpp"

Plant::Plant(int _hp, int _cooldown)
{
    hp = _hp;
    cooldown_time = _cooldown;
}

void Plant::render(RenderWindow &window)
{
    window.draw(sprite);
}

void Plant::set_position(Vector2f pos)
{
    position = pos;
    sprite.setPosition(position);
}