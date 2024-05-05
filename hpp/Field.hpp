#include "include.hpp"

#ifndef FIELD_HPP
#define FIELD_HPP

typedef struct Tile
{
    Vector2f position;
    bool is_occupied;
} Tile;

class Field
{
public:
    Field();
    void occupy();
    void draw_background(RenderWindow &window);

private:
    float scale;
    vector<Tile> tiles;
    Texture bg_texture;
    Sprite bg_sprite;
};

#endif