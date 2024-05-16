#include "include.hpp"
#include "Sunflower.hpp"
#include "AttackerPlant.hpp"
#include "Peashooter.hpp"
#include "Zombie.hpp"
#include "Plant.hpp"
#include "Settings.hpp"
#include "Sun.hpp"

#ifndef FIELD_HPP
#define FIELD_HPP

typedef struct Tile
{
    Vector2f position;
    bool is_occupied = false;
    int row;
    int col;
    IntRect rect;
    Plant *plant;
} Tile;

void print_settings(Settings settings);

class Field
{
public:
    Field();
    void draw_background(RenderWindow &window);
    bool contains(Vector2i mouse_position);
    void plant(string seed_name, Vector2i mouse_position);
    void update();
    void tick();
    void set_settings(Settings &_settings);
    bool are_all_zombies_dead();
    bool are_zombies_passed_the_yard();
    vector<Sun *> get_produced_suns();
    void delete_out_suns();
    void occupy();
    void delete_all();
    bool is_new_plant_planted();

private:
    void plant_sunflower(Tile &tile);
    void plant_peashooter(Tile &tile);
    void plant_snowpea(Tile &tile);
    void plant_wallnut(Tile &tile);
    void plant_melonpult(Tile &tile);
    void tiles_init();
    vector<int> generate_random_number(int num);
    void update_zombies_count();
    void zombie_specifier(int row);
    void zombie_spawner();
    void update_zombies();
    void update_attacker_plants();
    void update_sunflowers();
    void update_wallnuts();
    void update_shots();
    void handle_shots_intersections();
    bool all_zombies_dead;
    bool zombies_passed_the_yard;
    bool new_plant_planted;
    bool is_zombie_towards(AttackerPlant *the_plant);
    Tile *plant_tile_finder(Plant *the_plant);
    vector<vector<Tile>> tiles;
    vector<AttackerPlant *> attacker_plants;
    vector<Plant *> wallnuts;
    vector<Sunflower *> sunflowers;
    vector<Sun *> produced_suns;
    vector<vector<Shot *>> shots;
    Texture bg_texture;
    Sprite bg_sprite;
    vector<vector<Zombie *>> zombies;
    vector<int> zombies_per_row;
    int attack_time;
    int wave_interval;
    int zombies_count;
    int zombies_increase_rate;
    int passed_time;
    Clock zombie_clock;
    Clock zombie_clock_2;
    float zombies_update_time;
    Settings settings;
};

#endif