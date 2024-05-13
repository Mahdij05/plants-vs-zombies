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
    Sunflower sunflower;
    Zombie zombie;
    vector<Zombie *> zombies;
    vector<int> zombies_per_row;
    Texture main_menu_texture;
    Sprite main_menu_sprite;
    IntRect start_button;
    SeedSlots seed_slots;
    Clock clock;
    Clock sun_clock;
    vector<Sun *> suns;
    SoundBuffer sun_collected_buffer;
    Sound sun_collected_sound;
    Music in_game_music;
    int sun_supply;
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