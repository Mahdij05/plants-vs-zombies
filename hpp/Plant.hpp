#include "include.hpp"

#ifndef PLANTS_HPP
#define PLANTS_HPP

class Plant
{
public:
    Plant(int _hp, int _cooldown);
    void draw(RenderWindow &window);
    void set_position(Vector2f pos);
    void become_wallnut();
    void set_row(int _row);
    void get_eaten(int damage);
    void tick();
    bool is_dead();
    int get_row();
    FloatRect get_rect();

protected:
    Vector2f position;
    Texture texture;
    Sprite sprite;
    bool dead;
    int row;
    int hp;
    int passed_time;
    int cooldown_time;
    float scale;
};

#endif