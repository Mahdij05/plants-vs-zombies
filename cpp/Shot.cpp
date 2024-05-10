#include "../hpp/Shot.hpp"

Shot::Shot(int _damage, int _speed)
{
    damage = _damage;
    speed = _speed;
}

void Shot::hit(Zombie *the_zombie)
{
    // the_zombie->get_hit(damage);
}

void Shot::move()
{
    sprite.move(speed, 0);
}

Pea::Pea(int damage, int speed) : Shot(damage, speed)
{
    texture.loadFromFile(PICS_PATH + "");
}

SnowpeaShot::SnowpeaShot(int damage, int speed) : Shot(damage, speed)
{
    texture.loadFromFile(PICS_PATH + "");
}

void Melon::move()
{
}