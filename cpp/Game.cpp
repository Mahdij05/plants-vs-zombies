#include "../hpp/Game.hpp"

class Field;
class Sunflower;

Game::Game(int width, int height)
    : field(), start_button(START_LEFT_X, START_TOP_Y, START_WIDTH, START_HEIGHT), state(MAIN_MENU), zombie(1, 10, 10, 10, 1, "Zombie.png"), zombies_per_row(5)
{
    window.create(VideoMode(width, height), GAME_NAME);
    window.setFramerateLimit(MAX_FPS);
    main_menu_texture.loadFromFile(PICS_PATH + "mainmenu.png");
    main_menu_sprite.setTexture(main_menu_texture);
    crazy_dave_texture.loadFromFile(PICS_PATH + "crazydave.png");
    crazy_dave_sprite.setTexture(crazy_dave_texture);
    crazy_dave_quote_texture.loadFromFile(PICS_PATH + "crazydave_quote.png");
    crazy_dave_quote_sprite.setTexture(crazy_dave_quote_texture);
    crazy_dave_sprite.setPosition(CRAZY_DAVE_POS);
    crazy_dave_quote_sprite.setPosition(CRAZY_DAVE_QOUTE_POS);
    game_over_texture.loadFromFile(PICS_PATH + "gameover.png");
    game_over_sprite.setTexture(game_over_texture);
    game_over_sprite.setPosition(GAME_OVER_POS);
    read_settings();
    field.set_settings(settings);
    seed_slots.set_settings(settings);
    sun_collected_buffer.loadFromFile(AUDIO_PATH + "sun_collected.ogg");
    sun_collected_sound.setBuffer(sun_collected_buffer);
    crazy_dave_buffer.loadFromFile(AUDIO_PATH + "crazydave.ogg");
    crazy_dave_sound.setBuffer(crazy_dave_buffer);
    victory_buffer.loadFromFile(AUDIO_PATH + "victory.ogg");
    victory_sound.setBuffer(victory_buffer);
    defeat_buffer.loadFromFile(AUDIO_PATH + "defeat.ogg");
    defeat_sound.setBuffer(defeat_buffer);
    nooo_buffer.loadFromFile(AUDIO_PATH + "nooo.ogg");
    nooo_sound.setBuffer(nooo_buffer);
    in_game_music.openFromFile(AUDIO_PATH + "in_game_music.ogg");
    main_menu_music.openFromFile(AUDIO_PATH + "mainmenu_music.ogg");
    main_menu_music.setLoop(true);
    in_game_music.setLoop(true);
}

// void print_settings(Settings settings)
// {
//     std::cout << "Zombie Settings:\n";
//     for (int i = 0; i < NUM_OF_ZOMBIES_TYPE; i++)
//     {
//         std::cout << "Zombie Type " << i + 1 << " - Damage: " << settings.zombie_settings[i].damage
//                   << ", HP: " << settings.zombie_settings[i].hp
//                   << ", Hit Rate: " << settings.zombie_settings[i].hit_rate
//                   << ", Speed: " << settings.zombie_settings[i].speed << std::endl;
//     }

//     std::cout << "\nPlant Settings:\n";
//     for (int i = 0; i < NUM_OF_PLANTS_TYPE; i++)
//     {
//         std::cout << "Plant Type " << i + 1 << " - Damage: " << settings.plant_settings[i].damage
//                   << ", HP: " << settings.plant_settings[i].hp
//                   << ", Cool Down: " << settings.plant_settings[i].cool_down
//                   << ", Hit Rate: " << settings.plant_settings[i].hit_rate
//                   << ", Speed: " << settings.plant_settings[i].speed
//                   << ", Price: " << settings.plant_settings[i].price << std::endl;
//     }

//     std::cout << "\nOther Settings:\n";
//     std::cout << "Attack Total Time: " << settings.attack_time << std::endl;
//     std::cout << "Attack Period Time: " << settings.attack_wave_interval << std::endl;
//     std::cout << "Zombies Starting Count: " << settings.zombies_starting_count << std::endl;
//     std::cout << "Zombies Increase Rate: " << settings.zombies_increase_rate << std::endl;
//     std::cout << "Sun Speed: " << settings.sun_speed << std::endl;
//     std::cout << "Sun Interval: " << settings.sun_interval << std::endl;
// }
void Game::run()
{
    main_menu_music.play();
    while (window.isOpen() && state != EXIT)
    {
        update();
        render();
        handle_events();
    }
    exit(0);
}

void Game::tick()
{
    field.tick();
    seed_slots.tick();
    clock.restart();
}

void Game::update()
{
    switch (state)
    {
    case (IN_GAME):
        if (clock.getElapsedTime().asSeconds() >= 1)
            tick();
        field.update();
        update_suns();
        if (field.are_all_zombies_dead())
        {
            state = VICTORY_SCREEN;
            in_game_music.stop();
            victory_sound.play();
            crazy_dave_sound.play();
        }
        else if (field.are_zombies_passed_the_yard())
        {
            state = GAMEOVER_SCREEN;
            in_game_music.stop();
            defeat_sound.play();
            nooo_sound.play();
        }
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
        draw_suns();
        break;
    case (PAUSE_MENU):
        break;
    case (MAIN_MENU):
        window.draw(main_menu_sprite);
        break;
    case (VICTORY_SCREEN):
        field.draw_background(window);
        window.draw(crazy_dave_sprite);
        window.draw(crazy_dave_quote_sprite);
        break;
    case (GAMEOVER_SCREEN):
        field.draw_background(window);
        window.draw(game_over_sprite);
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
        {
            state = IN_GAME;
            main_menu_music.stop();
            in_game_music.play();
        };
        break;

    case IN_GAME:
        handle_suns_press(mouse_position);
        if (field.contains(mouse_position))
        {
            if (seed_slots.has_sun_supply() && !seed_slots.is_down(window))
            {
                seed_slots.pay();
                seed_slots.cool(window);
                field.plant(seed_slots.get_selected_seed_name(), mouse_position);
            }
        }
        else if (seed_slots.contains(mouse_position))
            seed_slots.handle_mouse_press(mouse_position);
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

void Game::update_suns()
{
    int sun_speed = settings.sun_speed;
    int sun_interval = settings.sun_interval;
    static bool firstUpdate = true;
    static Time startTime;
    if (firstUpdate)
    {
        startTime = sun_clock.getElapsedTime();
        firstUpdate = false;
    }

    Time time = sun_clock.getElapsedTime() - startTime;
    float time_elapsed = time.asSeconds();
    if (time_elapsed >= sun_interval)
    {
        suns.push_back(new Sun(sun_speed));
        sun_clock.restart();
        startTime = sun_clock.getElapsedTime();
    }
    for (int i = 0; i < suns.size(); i++)
    {
        if (suns[i]->is_out())
        {
            delete suns[i];
            suns.erase(suns.begin() + i);
        }
    }
    field.delete_out_suns();
    for (int i = 0; i < suns.size(); i++)
    {
        suns[i]->fall();
    }
    for (int j = 0; j < field.get_produced_suns().size(); j++)
    {
        field.get_produced_suns()[j]->fall();
    }
}

void Game::draw_suns()
{
    for (int i = 0; i < suns.size(); i++)
    {
        suns[i]->draw(window);
    }
    for (int j = 0; j < field.get_produced_suns().size(); j++)
    {
        field.get_produced_suns()[j]->draw(window);
    }
}

void Game::handle_suns_press(Vector2i mouse_position)
{
    for (int i = 0; i < suns.size(); i++)
    {
        if (suns[i]->contains(mouse_position) && !suns[i]->has_collected())
        {
            sun_collected_sound.play();
            suns[i]->reverse_speed();
            seed_slots.gain_sun();
            suns[i]->become_collected();
        }
    }
    for (int j = 0; j < field.get_produced_suns().size(); j++)
    {
        if (field.get_produced_suns()[j]->contains(mouse_position) && !field.get_produced_suns()[j]->has_collected())
        {
            sun_collected_sound.play();
            field.get_produced_suns()[j]->collect_sun();
            seed_slots.gain_sun();
            field.get_produced_suns()[j]->become_collected();
        }
    }
}