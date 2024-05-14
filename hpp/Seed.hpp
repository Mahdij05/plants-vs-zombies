#include "include.hpp"
#include "Settings.hpp"

#ifndef SEED_HPP
#define SEED_HPP

class Seed
{
public:
    Seed(string image_name, Vector2f position, int _cost, int _cool_down);
    void draw(RenderWindow &window);
    Sprite get_sprite();
    string get_name();
    bool contains(Vector2i mouse_position);
    void select();
    void deselect();
    int get_cost();
    void cool(int time);
    bool is_cooled_down();
    void cool_down_check(int time,RenderWindow &window);
    void set_cool_down(int _cool_down);
    void set_cost(int _cost);
    void set_texts();

private:
    Texture texture;
    Sprite sprite;
    Font price_font;
    Text price_text;
    string name;
    int cost;
    int cool_down;
    bool is_down;
    int cool_down_start;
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
    void cool(RenderWindow &window);
    bool is_down(RenderWindow &window);
    void set_settings(Settings &_settings);
    void set_texts();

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
    Settings settings;
};

#endif