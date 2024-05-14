#include "../hpp/Shot.hpp"

Shot::Shot(int _damage, int _speed)
{
    damage = _damage;
    speed = _speed;
    popped = false;
}

void Shot::hit(Zombie *the_zombie)
{
    popped = true;
    the_zombie->get_hit(damage);
}

void Shot::move()
{
    sprite.move(speed, 0);
}

void Shot::draw(RenderWindow &window)
{
    window.draw(sprite);
}

bool Shot::is_popped()
{
    return popped;
}

bool Shot::is_out()
{
    return (sprite.getPosition().x + sprite.getGlobalBounds().width > WIDTH);
}

void Shot::handle_intersection(vector<Zombie *> &same_row_zombies)
{
    for (int i = 0; i < same_row_zombies.size(); i++)
        if (sprite.getGlobalBounds().intersects(same_row_zombies[i]->get_rect()))
        {
            hit(same_row_zombies[i]);
            same_row_zombies[i]->get_hit(damage);
            if (same_row_zombies[i]->is_dead)
            {
                delete same_row_zombies[i];
                same_row_zombies.erase(same_row_zombies.begin() + i);
            }
            return;
        }
}

Pea::Pea(int damage, int speed, Vector2f starting_position) : Shot(damage, speed)
{
    texture.loadFromFile(PICS_PATH + "pea.png");
    sprite.setTexture(texture);
    sprite.setPosition(starting_position);
}

SnowpeaShot::SnowpeaShot(int damage, int speed, Vector2f starting_position) : Shot(damage, speed)
{
    texture.loadFromFile(PICS_PATH + "snowpeashot.png");
    sprite.setTexture(texture);
    sprite.setPosition(starting_position);
}

void SnowpeaShot::hit(Zombie *the_zombie)
{
    Shot::hit(the_zombie);
    the_zombie->freeze();
}

void Melon::move()
{
}