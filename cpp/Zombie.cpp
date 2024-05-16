#include "../hpp/Zombie.hpp"
#include "../hpp/Field.hpp"

Zombie ::Zombie(int row, int _damage, int _health, int _hit_rate, float _speed, string image_name)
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
    is_mouth_empty = true;
    passed_time = 0;
    frozen_time = NOT_FROZEN;
    eating_buffer.loadFromFile(AUDIO_PATH + "eating_sound.ogg");
    eating_sound.setBuffer(eating_buffer);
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
    cout << "shot dmg: " << shot_damage << "\thealth: " << health << endl;
    if (health < 0)
    {
        cout << "dead";
        is_dead = true;
    }
}

FloatRect Zombie::get_rect()
{
    return sprite.getGlobalBounds();
}

void Zombie::handle_intersection(vector<Tile> &same_row_tiles)
{
    if (frozen_time == 0)
        unfreeze();
    bool is_reached_a_plant = false;
    for (Tile &tile : same_row_tiles)
    {
        if (tile.is_occupied == false)
            continue;
        if (sprite.getGlobalBounds().intersects(tile.plant->get_rect()))
        {
            is_reached_a_plant = true;
            if ((passed_time % hit_rate == 0 && passed_time != 0) || is_mouth_empty == true)
                eat(tile.plant);
            break;
        }
    }
    if (!is_reached_a_plant)
    {
        is_mouth_empty = true;
        move();
    }
    else
        is_mouth_empty = false;
}

void Zombie::eat(Plant *the_plant)
{
    cout << "PASSED TIME: " << passed_time << "IS EMPTY MOUTH: " << is_mouth_empty << endl;
    the_plant->get_eaten(damage);
    is_mouth_empty = false;
    passed_time = 0;
    eating_sound.play();
}

void Zombie::tick()
{
    passed_time++;
    frozen_time--;
}

void Zombie::freeze()
{
    if (!is_frozen)
    {
        speed *= ZOMBIE_FROZEN_SPEED_RATIO;
        frozen_time = FROZEN_PEA_IMPACT_DURATION;
        is_frozen = true;
    }
}

void Zombie::unfreeze()
{
    is_frozen = false;
    speed /= ZOMBIE_FROZEN_SPEED_RATIO;
    frozen_time = NOT_FROZEN;
}

bool Zombie::is_passed_the_yard()
{
    return (get_rect().left + get_rect().width < TOP_LEFT_X);
}