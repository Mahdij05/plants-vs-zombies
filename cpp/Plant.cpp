#include "../hpp/Plant.hpp"

Plant::Plant(int _hp, int _cooldown)
{
    passed_time = 0;
    hp = _hp;
    cooldown_time = _cooldown;
    dead = false;
}

void Plant::draw(RenderWindow &window)
{
    window.draw(sprite);
}

void Plant::set_position(Vector2f pos)
{
    position = pos;
    sprite.setPosition(position);
}

void Plant::become_wallnut()
{
    texture.loadFromFile(PICS_PATH + "wallnut.png");
    sprite.setTexture(texture);
}

void Plant::tick()
{
    passed_time++;
}

void Plant::set_row(int _row)
{
    row = _row;
}

FloatRect Plant::get_rect()
{
    return sprite.getGlobalBounds();
}

void Plant::get_eaten(int damage)
{
    hp -= damage;
    if (hp <= 0)
        dead = true;
}

bool Plant::is_dead()
{
    return dead;
}

int Plant::get_row()
{
    return row;
}