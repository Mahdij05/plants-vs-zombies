#include "include.hpp"

#ifndef SUN_HPP
#define SUN_HPP

class Sun
{
public:
    Sun(int _speed);
    void fall();
    void set_initial_position();
    void draw(RenderWindow &window);
    bool is_out();
    bool contains(Vector2i mouse_position);
    void reverse_speed();
    void set_position(Vector2f pos);
    void collect_sun();
    void become_collected();
    bool has_collected();

private:
    Texture texture;
    Sprite sprite;
    float speed_y;
    float speed_x;
    bool is_collected;
};

#endif