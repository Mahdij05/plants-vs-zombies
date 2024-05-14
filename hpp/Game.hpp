#include "include.hpp"
#include "Settings.hpp"
#include "Field.hpp"
#include "Plant.hpp"
#include "Sunflower.hpp"
#include "Seed.hpp"
#include "Zombie.hpp"
#include "Sun.hpp"

#ifndef GAME_HPP
#define GAME_HPP

const int START_LEFT_X = 204;
const int START_TOP_Y = 545;
const int START_WIDTH = 600;
const int START_HEIGHT = 67;

enum State
{
    IN_GAME,
    PAUSE_MENU,
    MAIN_MENU,
    VICTORY_SCREEN,
    GAMEOVER_SCREEN,
    EXIT
};

// void print_settings(Settings settings);

class Game
{
public:
    Game(int _width, int _height);
    //~Game();
    void run();
    RenderWindow window;

private:
    State state = IN_GAME;
    Settings settings;
    Field field;
    Zombie zombie;
    vector<Zombie *> zombies;
    vector<int> zombies_per_row;
    Texture main_menu_texture;
    Sprite main_menu_sprite;
    Texture crazy_dave_texture;
    Sprite crazy_dave_sprite;
    Texture crazy_dave_quote_texture;
    Sprite crazy_dave_quote_sprite;
    Sprite game_over_sprite;
    Texture game_over_texture;
    IntRect start_button;
    SeedSlots seed_slots;
    Clock clock;
    Clock sun_clock;
    vector<Sun *> suns;
    SoundBuffer sun_collected_buffer;
    Sound sun_collected_sound;
    SoundBuffer victory_buffer;
    Sound victory_sound;
    SoundBuffer crazy_dave_buffer;
    Sound crazy_dave_sound;
    SoundBuffer nooo_buffer;
    Sound nooo_sound;
    SoundBuffer defeat_buffer;
    Sound defeat_sound;
    Music in_game_music;
    Music main_menu_music;
    void read_settings();
    void tick();
    void update();
    void render();
    void handle_events();
    void handle_mouse_press(Event the_event);
    void handle_mouse_release(Event the_event);
    void update_suns();
    void draw_suns();
    void handle_suns_press(Vector2i mouse_position);
};

#endif