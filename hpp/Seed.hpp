#include "include.hpp"

#ifndef SEED_HPP
#define SEED_HPP

class Seed
{
public:
    Seed(string image_name, Vector2f position, int _cost);
    void draw(RenderWindow &window);
    Sprite get_sprite();
    string get_name();
    bool contains(Vector2i mouse_position);
    void select();
    void deselect();
    int get_cost();

private:
    Texture texture;
    Sprite sprite;
    Font price_font;
    Text price_text;
    string name;
    int cost;
};

class SeedSlots
{
public:
    SeedSlots();
    void draw(RenderWindow &window);
    bool contains(Vector2i mouse_position);
    void handle_mouse_press(Vector2i mouse_position);
    Seed *find_seed_by_name(string seed_name);
    string get_selected_seed_name();
    void tick();
    void gain_sun();
    bool has_sun_supply();
    void pay();

private:
    bool seed_selected;
    int passed_time;
    int sun_supply;
    string selected_seed_name;
    Seed seeds[NUM_OF_PLANTS_TYPE];
    Texture background_texture;
    Sprite background_sprite;
    Font sun_supply_font;
    Text sun_supply_text;
};

#endif