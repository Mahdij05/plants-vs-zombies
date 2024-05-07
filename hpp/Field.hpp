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
    void tiles_init();
    vector<vector<Tile>> get_tiles();

private:
    vector<vector<Tile>> tiles;
    Texture bg_texture;
    Sprite bg_sprite;
};

#endif