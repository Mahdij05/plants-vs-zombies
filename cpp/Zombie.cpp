#include "../hpp/Zombie.hpp"

Zombie ::Zombie(int row, int _damage, int _health, int _hit_rate, int _speed, string image_name)
{
    assert(row >= 0 && row <= 4);
    sprite.setPosition(WIDTH, TOP_LEFT_Y + row * TILE_HEIGHT - ZOMBIE_SHIFT);
    damage = _damage;
    health = _health;
    hit_rate = _hit_rate;
    speed = _speed;
    texture.loadFromFile(PICS_PATH + image_name);
    sprite.setTexture(texture);
    is_dead = false;
}
void Zombie::draw(RenderWindow &window)
{
    window.draw(sprite);
}
void Zombie::move()
{
    sprite.move(-speed, 0);
}
void Zombie::get_hit(int shot_damage)
{
    health -= shot_damage;
    if (health < 0)
    {
        is_dead = true;
    }
}

FloatRect Zombie::get_rect()
{
    return sprite.getGlobalBounds();
}
