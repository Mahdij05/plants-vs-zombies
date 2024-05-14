#include "Plant.hpp"
#include "Sun.hpp"

#ifndef SUNFLOWER_HPP
#define SUNFLOWER_HPP

class Sunflower : public Plant
{
public:
    Sunflower(int _p_rate, int hp);
    int get_pr();
    bool has_new_sun();
    Vector2f get_position();

private:
    int produce_rate;
    vector<Sun*> suns;
};

#endif