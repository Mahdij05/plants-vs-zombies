#include "../hpp/Zombie.hpp"
#include "../hpp/Field.hpp"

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

void Zombie::handle_intersection(vector<Tile> &same_row_tiles)
{
    bool is_reached_a_plant = false;
    for (Tile &tile : same_row_tiles)
    {
        if (tile.is_occupied == false)
            continue;
        if (sprite.getGlobalBounds().intersects(tile.plant->get_rect()))
        {
            is_reached_a_plant = true;
            eat(tile.plant);
            break;
        }
    }
    if (!is_reached_a_plant)
        move();
}

void Zombie::eat(Plant *the_plant)
{
    the_plant->get_eaten(damage);
}