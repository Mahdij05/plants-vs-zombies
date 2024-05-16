#include "include.hpp"

#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

class Plant;
struct Tile;

class Zombie
{
public:
    Zombie(int row, int _damage, int _health, int _hit_rate, float _speed, string image_path);
    void draw(RenderWindow &window);
    void move();
    void tick();
    void get_hit(int shot_damage);
    void handle_intersection(vector<Tile> &same_row_tiles);
    void eat(Plant *the_plant);
    void freeze();
    void unfreeze();
    bool is_passed_the_yard();
    bool is_dead;
    FloatRect get_rect();

private:
    int damage;
    int health;
    int hit_rate;
    float speed;
    bool is_mouth_empty;
    int passed_time;
    int frozen_time;
    bool is_frozen;
    Texture texture;
    Sprite sprite;
    SoundBuffer eating_buffer;
    Sound eating_sound;
};
#endif