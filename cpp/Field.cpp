#include "../hpp/Field.hpp"

Field::Field()
{
    bg_texture.loadFromFile(PICS_PATH + "background.png");
    bg_sprite.setTexture(bg_texture);
    tiles_init();
}

void Field::draw_background(RenderWindow &window)
{
    window.draw(bg_sprite);
}

void Field::tiles_init()
{
    tiles.resize(TILE_PER_ROW);
    for (int i = 0; i < tiles.size(); i++)
    {
        tiles[i].resize(TILE_PER_COL);
    }
    float dx = (BOTTOM_RIGHT_X - TOP_LEFT_X) / (float)TILE_PER_ROW;
    float dy = (BOTTOM_RIGHT_Y - TOP_LEFT_Y) / (float)TILE_PER_COL;
    Vector2f first_tile_pos;
    first_tile_pos.x = TOP_LEFT_X;
    first_tile_pos.y = TOP_LEFT_Y;
    
    for (int i = 0; i < tiles.size(); i++)
    {
        for (int j = 0; j < tiles[i].size(); j++)
        {
            tiles[i][j].position.x = first_tile_pos.x + (dx * i);
            tiles[i][j].position.y = first_tile_pos.y + (dy * j);
        }
    }
}

vector<vector<Tile>> Field::get_tiles()
{
    return tiles;
}