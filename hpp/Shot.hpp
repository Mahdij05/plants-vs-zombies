#include "include.hpp"
#include "Zombie.hpp"

#ifndef SHOT_HPP
#define SHOT_HPP

class Shot
{
public:
    Shot(int _damage, int _speed);
    virtual void move() = 0;
    virtual void hit(Zombie *the_zombie);

protected:
    Sprite sprite;
    Texture texture;
    int damage;
    int speed;
};

class Pea : Shot
{
public:
    Pea(int damage, int speed);
    void move();
};

class SnowpeaShot : Shot
{
public:
    void move();
    void hit();

private:
    int freeze_duration;
};

class Melon : Shot
{
public:
    void move();
};

#endif