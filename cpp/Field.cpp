#include "../hpp/Field.hpp"

Field::Field()
    : tiles(TILE_PER_COL)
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
    for (int i = 0; i < tiles.size(); i++)
        tiles[i].resize(TILE_PER_ROW);

    for (int i = 0; i < tiles.size(); i++)
        for (int j = 0; j < tiles[i].size(); j++)
        {
            tiles[i][j].position = {TOP_LEFT_X + (TILE_WIDTH * j), TOP_LEFT_Y + (TILE_HEIGHT * i)};
            tiles[i][j].rect = IntRect(tiles[i][j].position.x, tiles[i][j].position.y, TILE_WIDTH, TILE_HEIGHT);
        }
}

vector<vector<Tile>> Field::get_tiles()
{
    return tiles;
}