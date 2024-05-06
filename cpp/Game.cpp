#include "../hpp/Game.hpp"

class Field;
class SunFlower;

Game::Game(int width, int height)
    : field(), sunflower(0, 0, 0, 0)
{
    window.create(VideoMode(width, height), GAME_NAME);
    window.setFramerateLimit(MAX_FPS);
    state = IN_GAME;
}

void Game::run()
{
    while (window.isOpen() && state != EXIT)
    {
        update();
        render();
        handle_events();
    }
    exit(0);
}

void Game::update()
{
    switch (state)
    {
    case (IN_GAME):
        break;
    case (PAUSE_MENU):
        break;
    case (MAIN_MENU):
        break;
    case (VICTORY_SCREEN):
        break;
    case (GAMEOVER_SCREEN):
        break;
    default:
        break;
    }
}

void Game::render()
{
    window.clear();
    switch (state)
    {
    case (IN_GAME):
        field.draw_background(window);
        position_test();
        // sunflower.render(window);
        break;
    case (PAUSE_MENU):
        break;
    case (MAIN_MENU):
        break;
    case (VICTORY_SCREEN):
        break;
    case (GAMEOVER_SCREEN):
        break;
    default:
        break;
    }
    window.display();
}

void Game::handle_events()
{
    Event event;
    while (window.pollEvent(event))
    {
        switch (event.type)
        {
        case (Event::Closed):
            window.close();
            state = EXIT;
            break;
        case (Event::MouseButtonPressed):
            handle_mouse_press(event);
            break;
        case (Event::MouseButtonReleased):
            handle_mouse_release(event);
            break;
        default:
            break;
        }
    }
}

void Game::handle_mouse_press(Event the_event)
{
    // to fill
}

void Game::handle_mouse_release(Event the_event)
{
    // to fill
}

void Game::position_test()
{
    field.tiles_init();
    vector<vector<SunFlower *>> Sunfs(TILE_PER_ROW);
    for (int i = 0; i < TILE_PER_ROW; i++)
    {
        for (int j = 0; j < TILE_PER_COL; j++)
        {
            Sunfs[i].push_back(new SunFlower(10, 20, 50, 20));
        }
    }
    for (int s = 0; s < TILE_PER_ROW; s++)
    {
        for (int t = 0; t < TILE_PER_COL; t++)
        {
            Sunfs[s][t]->set_position(field.get_tiles()[s][t].position);
            Sunfs[s][t]->render(window);
        }
        cout << endl;
    }
}