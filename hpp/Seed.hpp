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
    string get_selected_seed_name(Vector2i mouse_position);

private:
    Seed seeds[NUM_OF_PLANTS_TYPE];
    Texture background_texture;
    Sprite background_sprite;
};

#endif