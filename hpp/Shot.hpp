#include "include.hpp"
#include "Zombie.hpp"

#ifndef SHOT_HPP
#define SHOT_HPP

class Shot
{
public:
    Shot(int _damage, int _speed);
    virtual void move();
    virtual void hit(Zombie *the_zombie);
    void draw(RenderWindow &window);
    void handle_intersection(vector<Zombie *> &same_row_zombies);
    bool is_popped();
    bool is_out();

protected:
    Sprite sprite;
    Texture texture;
    int damage;
    int speed;
    bool popped;
};

class Pea : public Shot
{
public:
    Pea(int damage, int speed, Vector2f starting_position);
};

class SnowpeaShot : public Shot
{
public:
    SnowpeaShot(int damage, int speed, Vector2f starting_position);
    void hit(Zombie *the_zombie);

private:
    int freeze_duration;
};

class Melon : public Shot
{
public:
    void move();
};

#endif