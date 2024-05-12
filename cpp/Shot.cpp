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
    // cout << sprite.getPosition().x << " , " << sprite.getPosition().y << endl;
}

void Shot::draw(RenderWindow &window)
{
    window.draw(sprite);
}

Pea::Pea(int damage, int speed, Vector2f starting_position) : Shot(damage, speed)
{
    texture.loadFromFile(PICS_PATH + "pea.png");
    sprite.setTexture(texture);
    sprite.setPosition(starting_position);
}

SnowpeaShot::SnowpeaShot(int damage, int speed, Vector2f starting_position) : Shot(damage, speed)
{
    texture.loadFromFile(PICS_PATH + "pea.png");
    sprite.setTexture(texture);
    sprite.setPosition(starting_position);
}

void Melon::move()
{
}