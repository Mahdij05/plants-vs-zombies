#include "include.hpp"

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
    Game(int width, int height);
    ~Game();
    void run();
    RenderWindow window;

private:
    State state;
    void update();
    void render();
    void handle_events();
    void hande_mouse_press(Event the_event);
    void hande_mouse_release(Event the_event);
};