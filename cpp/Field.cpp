#include "../hpp/Field.hpp"

Field::Field()
    : tiles(TILE_PER_COL * TILE_PER_ROW)
{
    bg_texture.loadFromFile(PICS_PATH + "background.png");
    bg_texture.setSmooth(true);
    bg_sprite.setTexture(bg_texture);
    bg_sprite.scale(BACKGROUND_SCALE, BACKGROUND_SCALE);
    tiles_init();
}

void Field::draw_background(RenderWindow &window)
{
    window.draw(bg_sprite);
}

void Field::tiles_init()
{
    float dx = (TOP_LEFT_X - BOTTOM_RIGHT_X) / (float)TILE_PER_ROW;
    float dy = (TOP_LEFT_Y - BOTTOM_RIGHT_Y) / (float)TILE_PER_COL;
    Vector2f first_tile_pos;
    first_tile_pos.x = TOP_LEFT_X + (dx / 2.);
    first_tile_pos.y = BOTTOM_RIGHT_Y + (dy / 2.);
    for (int i = 0; i < tiles.size(); i++)
    {
        tiles[i].position.x = first_tile_pos.x + (dx * i);
        tiles[i].position.y = first_tile_pos.y - (dy * i);
    }
}