#include "../hpp/Game.hpp"

class Field;
class Sunflower;

Game::Game(int width, int height)
    : field(), sunflower(0, 0, 0, 0), start_button(START_LEFT_X, START_TOP_Y, START_WIDTH, START_HEIGHT), state(MAIN_MENU), zombie(1, 10, 10, 10, 1, "Zombie.png"), zombies_per_row(5)
{
    window.create(VideoMode(width, height), GAME_NAME);
    window.setFramerateLimit(MAX_FPS);
    main_menu_texture.loadFromFile(PICS_PATH + "mainmenu.png");
    main_menu_sprite.setTexture(main_menu_texture);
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
        update_zombies_count(50, 10, 1, 1);
        zombie_spawner();
        zombie_mover();
        zombies_draw();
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
                field.plant(seed_slots.get_selected_seed_name(), mouse_position);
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

vector<int> Game::generate_random_number(int num)
{
    vector<int> rows = {0, 1, 2, 3, 4};
    random_shuffle(rows.begin(), rows.end());
    vector<int> out;
    for (int j = 0; j < num; j++)
    {
        out.push_back(rows[j]);
    }
    return out;
}
void Game::zombie_specifier(int row)
{
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    mt19937 gen(seed);
    uniform_int_distribution<int> dist(1, 20);
    int random = dist(gen);
    if (random < 20)
    {
        zombies.push_back(new Zombie(row, 10, 10, 10, 1, "Zombie.png"));
    }
    else
    {
        zombies.push_back(new Zombie(row, 10, 10, 10, 1, "Yeti.png"));
    }
}

void Game::update_zombies_count(int attack_time, int wave_interval, int initial_zombies, int added_zombie)
{
    Time time = clock.getElapsedTime();
    int time_elapsed = time.asSeconds();
    cout << "HAMON : " << time_elapsed<< endl;
    if (time_elapsed <= attack_time && (time_elapsed % wave_interval) == 0)
    {
        int new_zombies_count = initial_zombies + added_zombie;
        cout << new_zombies_count << endl;
        while (new_zombies_count > 0)
        {
            if (new_zombies_count <= TILE_PER_COL)
            {
                vector<int> rows = generate_random_number(new_zombies_count);
                for (int i = 0; i < rows.size(); i++)
                {
                    zombies_per_row[rows[i]]++;
                }
            }
            else
            {
                vector<int> rows1 = generate_random_number(TILE_PER_COL);
                for (int i = 0; i < rows1.size(); i++)
                {
                    zombies_per_row[rows1[i]]++;
                }
            }
            new_zombies_count -= TILE_PER_COL;
            added_zombie++;
        }
    }
}

void Game::zombie_spawner()
{
    Time time = clock.getElapsedTime();
    int time_elapsed = time.asMilliseconds();
    if (time_elapsed % 1000 == 0)
    {
        for (int i = 0; i < zombies_per_row.size(); i++)
        {
            zombie_specifier(i);
            zombies_per_row[i]--;
        }
    }
}

void Game::zombie_mover()
{
    for (int i = 0; i < zombies.size(); i++)
    {
        zombies[i]->move();
    }
}

void Game::zombies_draw()
{
    for (int i = 0; i < zombies.size(); i++)
    {
        zombies[i]->draw(window);
    }
}