#include "include.hpp"
#include "Sunflower.hpp"
#include "AttackerPlant.hpp"
#include "Peashooter.hpp"

#ifndef FIELD_HPP
#define FIELD_HPP

typedef struct Tile
{
    Vector2f position;
    bool is_occupied = false;
    IntRect rect;
    Plant *plant;
} Tile;

class Field
{
public:
    Field();
    void occupy();
    void draw_background(RenderWindow &window);
    bool contains(Vector2i mouse_position);
    void plant(string seed_name, Vector2i mouse_position);
    void tiles_init();
    vector<vector<Tile>> get_tiles();

private:
    vector<vector<Tile>> tiles;
    vector<AttackerPlant *> attacker_plants;
    vector<Plant *> wallnuts;
    vector<Sunflower *> sunflowers;
    vector<Shot *> shots;
    Texture bg_texture;
    Sprite bg_sprite;
};

#endif