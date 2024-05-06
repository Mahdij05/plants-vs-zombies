#include "include.hpp"
#include "Field.hpp"
#include "Plant.hpp"

#ifndef GAME_HPP
#define GAME_HPP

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
    SunFlower sunflower;
    Texture main_menu_texture;
    Sprite main_menu_sprite;
    IntRect start_button;
    void update();
    void render();
    void handle_events();
    void handle_mouse_press(Event the_event);
    void handle_mouse_release(Event the_event);
};

#endif