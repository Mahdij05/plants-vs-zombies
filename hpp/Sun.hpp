#include "include.hpp"

#ifndef SUN_HPP
#define SUN_HPP

class Sun
{
public:
    Sun();
    void fall(int speed);
    void set_initial_position();

private:
    Texture texture;
    Sprite sprite;
};

#endif