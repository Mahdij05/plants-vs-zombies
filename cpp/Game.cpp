#include "../hpp/Game.hpp"

class Field;
class Sunflower;

Game::Game(int width, int height)
    : field(), sunflower(0, 0, 0), start_button(START_LEFT_X, START_TOP_Y, START_WIDTH, START_HEIGHT), state(MAIN_MENU), zombie(1, 10, 10, 10, 4, "giant.png")
{
    window.create(VideoMode(width, height), GAME_NAME);
    window.setFramerateLimit(MAX_FPS);
    main_menu_texture.loadFromFile(PICS_PATH + "mainmenu.png");
    main_menu_sprite.setTexture(main_menu_texture);
    read_settings();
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
        seed_slots.draw(window);
        zombie.draw(window);
        zombie.move();
        // sunflower.render(window);
        break;
    case (PAUSE_MENU):
        break;
    case (MAIN_MENU):
        window.draw(main_menu_sprite);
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
    Vector2i mouse_position(the_event.mouseButton.x, the_event.mouseButton.y);
    switch (state)
    {
    case MAIN_MENU:
        if (start_button.contains(mouse_position))
            state = IN_GAME;
        break;

    case IN_GAME:
        if (seed_slots.is_any_seed_selected())
        {
            if (field.contains(mouse_position))
            {
                // cout << seed_slots.get_selected_seed_name();
                field.plant(seed_slots.get_selected_seed_name(), mouse_position);
            }
        }
        else if (seed_slots.contains(mouse_position))
            seed_slots.select_seed(mouse_position);
        break;
    }
}

void Game::handle_mouse_release(Event the_event)
{
    // to fill
}

void Game::read_settings()
{
    ifstream settings_file("./files/settings.txt");
    assert(settings_file.is_open());
    string temp;
    string tempy;
    getline(settings_file, temp);
    getline(settings_file, temp);
    for (int i = 0; i < NUM_OF_ZOMBIES_TYPE; i++)
        settings_file >> temp >> settings.zombie_settings[i].damage >> settings.zombie_settings[i].hp >> settings.zombie_settings[i].hit_rate >> settings.zombie_settings[i].speed;
    getline(settings_file, temp);
    getline(settings_file, temp);
    getline(settings_file, temp);
    for (int i = 0; i < NUM_OF_PLANTS_TYPE; i++)
        settings_file >> tempy >> settings.plant_settings[i].damage >> settings.plant_settings[i].hp >> settings.plant_settings[i].cool_down >> settings.plant_settings[i].hit_rate >> settings.plant_settings[i].speed >> settings.plant_settings[i].price;
    getline(settings_file, temp);
    getline(settings_file, temp);
    getline(settings_file, temp);
    settings_file >> settings.attack_time >> settings.attack_wave_interval >> settings.zombies_starting_count >> settings.zombies_increase_rate;
    getline(settings_file, temp);
    getline(settings_file, temp);
    getline(settings_file, temp);
    settings_file >> settings.sun_speed >> settings.sun_interval;
    settings_file.close();
}