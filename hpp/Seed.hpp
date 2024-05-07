#include "include.hpp"

#ifndef SEED_HPP
#define SEED_HPP

class Seed
{
public:
    Seed(string image_path, Vector2f position);
    void draw(RenderWindow &window);
    void select();
    bool is_selected;

private:
    string cost;
    IntRect rect;
    Texture texture;
    Sprite sprite;
};

#endif