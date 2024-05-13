#include "include.hpp"

#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

class Plant;
struct Tile;

class Zombie
{
public:
    Zombie(int row, int _damage, int _health, int _hit_rate, int _speed, string image_path);
    void draw(RenderWindow &window);
    void move();
    void get_hit(int shot_damage);
    void handle_intersection(vector<Tile> &same_row_tiles);
    void eat(Plant *the_plant);
    bool is_dead;
    FloatRect get_rect();

private:
    int damage;
    int health;
    int hit_rate;
    int speed;
    Texture texture;
    Sprite sprite;
};
#endif