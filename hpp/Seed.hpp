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
    bool is_selected();
    bool contains(Vector2i mouse_position);
    void select();

private:
    Texture texture;
    Sprite sprite;
    string name;
    int cost;
    bool selected;
};

class SeedSlots
{
public:
    SeedSlots();
    void draw(RenderWindow &window);
    bool contains(Vector2i mouse_position);
    void select_seed(Vector2i mouse_position);
    bool is_any_seed_selected();
    string get_selected_seed_name();

private:
    bool seed_selected;
    string selected_seed_name;
    Seed seeds[NUM_OF_PLANTS_TYPE];
    Texture background_texture;
    Sprite background_sprite;
};

#endif