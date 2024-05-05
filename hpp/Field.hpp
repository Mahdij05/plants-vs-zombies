#include "include.hpp"

#ifndef FIELD_HPP
#define FIELD_HPP

const float TOP_LEFT_X = 258 * BACKGROUND_SCALE;
const float TOP_LEFT_Y = 71 * BACKGROUND_SCALE;
const float BOTTOM_RIGHT_X = 976 * BACKGROUND_SCALE;
const float BOTTOM_RIGHT_Y = 558 * BACKGROUND_SCALE;
const int TILE_PER_COL = 5;
const int TILE_PER_ROW = 9;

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

private:
    vector<Tile> tiles;
    Texture bg_texture;
    Sprite bg_sprite;
};

#endif