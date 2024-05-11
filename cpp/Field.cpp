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
    for (vector<Tile> &row : tiles)
        for (Tile &tile : row)
            if (tile.is_occupied == true)
                tile.plant->draw(window);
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

bool Field::contains(Vector2i mouse_position)
{
    Vector2f mouse_position_f(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y));
    return bg_sprite.getGlobalBounds().contains(mouse_position_f);
}

void Field::plant(string seed_name, Vector2i mouse_position)
{
    for (vector<Tile> &row : tiles)
        for (Tile &tile : row)
        {
            if (tile.rect.contains(mouse_position) && tile.is_occupied == false)
            {
                if (seed_name == "sunflower")
                {
                    // Sunflower *new_sunflower = new Sunflower(0, 0, 0, 0);
                    // sunflowers.push_back(new_sunflower);
                    // tile.is_occupied = true;
                    // tile.plant = new_sunflower;
                }
                else if (seed_name == "peashooter")
                {
                    Peashooter *new_peashooter = new Peashooter(10, 4, 10);
                    attacker_plants.push_back(new_peashooter);
                    new_peashooter->set_position(tile.position);
                    tile.is_occupied = true;
                    tile.plant = new_peashooter;
                }
                else if (seed_name == "snowpea")
                {
                    // Peashooter *new_snowpea = new Peashooter();
                    // attacker_plants.push_back(new_snowpea);
                    // tile.is_occupied = true;
                    // tile.plant = new_snowpea;
                }
                else if (seed_name == "wallnut")
                {
                    // Plant *new_wallnut = new Plant(0, 0, 0);
                    // wallnuts.push_back(new_wallnut);
                    // tile.is_occupied = true;
                    // tile.plant = new_wallnut;
                }
                else if (seed_name == "melonpult")
                {
                    // attacker_plants.push_back(new Melonpult());
                }
            }
        }
}