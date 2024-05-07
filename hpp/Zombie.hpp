#include "include.hpp"

#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

class Zombie
{
    public:
    Zombie(int row,int _damage ,int _health ,int _hit_rate ,int _speed, string image_path);
    void draw(RenderWindow &window);
    void move();


    private:
    Vector2i position;
    int damage;
    int health;
    int hit_rate;
    int speed;
    Texture texture;
    Sprite sprite;
};
#endif