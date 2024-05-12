#include "include.hpp"

#ifndef SUN_HPP
#define SUN_HPP

class Sun
{
public:
    Sun();
    void fall(int speed);
    void set_initial_position();
    void draw(RenderWindow &window);
    bool is_out();

private:
    Texture texture;
    Sprite sprite;
};

#endif