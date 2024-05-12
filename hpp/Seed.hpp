#include "include.hpp"

#ifndef SEED_HPP
#define SEED_HPP

class Seed
{
public:
    Seed(string image_name, Vector2f position);
    void draw(RenderWindow &window);
    Sprite get_sprite();
    string get_name();
    bool contains(Vector2i mouse_position);
    void select();
    void deselect();

private:
    Texture texture;
    Sprite sprite;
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

private:
    bool seed_selected;
    string selected_seed_name;
    Seed seeds[NUM_OF_PLANTS_TYPE];
    Texture background_texture;
    Sprite background_sprite;
    Font sun_supply_font;
    Text sun_supply_text;

};

#endif