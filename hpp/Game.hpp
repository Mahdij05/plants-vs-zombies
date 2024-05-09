#include "include.hpp"
#include "Field.hpp"
#include "Plant.hpp"
#include "Sunflower.hpp"
#include "Seed.hpp"
#include "Zombie.hpp"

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
    Field field;
    Sunflower sunflower;
    Zombie zombie;
    vector<Zombie *> zombies;
    vector<int> zombies_per_row;
    Texture main_menu_texture;
    Sprite main_menu_sprite;
    IntRect start_button;
    SeedSlots seed_slots;
    sf::Clock clock;
    void update();
    void render();
    void handle_events();
    void handle_mouse_press(Event the_event);
    void handle_mouse_release(Event the_event);
    vector<int> generate_random_number(int num);
    void update_zombies_count(int attack_time, int wave_interval, int initial_zombies, int added_zombie);
    void zombie_specifier(int row);
    void zombie_spawner();
    void zombie_mover();
    void zombies_draw();
};

#endif