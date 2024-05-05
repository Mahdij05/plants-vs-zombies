#include "../hpp/Game.hpp"
using namespace std;
using namespace sf;

Game::Game(int width, int height)
{
    window.create(VideoMode(width, height), GAME_NAME);
}
void Game::handle_events()
{
    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
            // else if (event.type == Event::MouseButtonPressed)
            // {
            //     hande_mouse_press(event);
            // }
            // else if (event.type == Event::MouseButtonReleased)
            // {
            //     hande_mouse_release(event);
            // }
        }
        window.display();
    }
}

void Game::run()
{
    handle_events();
}
