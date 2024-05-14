#include "../hpp/Field.hpp"

Field::Field()
    : tiles(TILE_PER_COL), zombies_per_row(TILE_PER_COL, 0), zombie_clock(), zombies(TILE_PER_COL), shots(TILE_PER_COL)
{
    bg_texture.loadFromFile(PICS_PATH + "background.png");
    bg_sprite.setTexture(bg_texture);
    tiles_init();
}

void print_settings(Settings settings)
{
    std::cout << "Zombie Settings:\n";
    for (int i = 0; i < NUM_OF_ZOMBIES_TYPE; i++)
    {
        std::cout << "Zombie Type " << i + 1 << " - Damage: " << settings.zombie_settings[i].damage
                  << ", HP: " << settings.zombie_settings[i].hp
                  << ", Hit Rate: " << settings.zombie_settings[i].hit_rate
                  << ", Speed: " << settings.zombie_settings[i].speed << std::endl;
    }

    std::cout << "\nPlant Settings:\n";
    for (int i = 0; i < NUM_OF_PLANTS_TYPE; i++)
    {
        std::cout << "Plant Type " << i + 1 << " - Damage: " << settings.plant_settings[i].damage
                  << ", HP: " << settings.plant_settings[i].hp
                  << ", Cool Down: " << settings.plant_settings[i].cool_down
                  << ", Hit Rate: " << settings.plant_settings[i].hit_rate
                  << ", Speed: " << settings.plant_settings[i].speed
                  << ", Price: " << settings.plant_settings[i].price << std::endl;
    }

    std::cout << "\nOther Settings:\n";
    std::cout << "Attack Total Time: " << settings.attack_time << std::endl;
    std::cout << "Attack Period Time: " << settings.attack_wave_interval << std::endl;
    std::cout << "Zombies Starting Count: " << settings.zombies_starting_count << std::endl;
    std::cout << "Zombies Increase Rate: " << settings.zombies_increase_rate << std::endl;
    std::cout << "Sun Speed: " << settings.sun_speed << std::endl;
    std::cout << "Sun Interval: " << settings.sun_interval << std::endl;
}

void Field::draw_background(RenderWindow &window)
{
    window.draw(bg_sprite);
    for (vector<Tile> &row : tiles)
        for (Tile &tile : row)
            if (tile.is_occupied == true)
                tile.plant->draw(window);

    for (int i = 0; i < zombies.size(); i++)
        for (int j = 0; j < zombies[i].size(); j++)
            zombies[i][j]->draw(window);

    for (auto &row : shots)
        for (Shot *shot : row)
            shot->draw(window);
}

void Field::update()
{
    handle_intersections();
    if (passed_time <= attack_time)
        update_zombies_count();
    zombie_spawner();
    zombie_mover();

    for (AttackerPlant *attacker_plant : attacker_plants)
    {
        if (attacker_plant->is_dead())
        {
            attacker_plants.erase(remove(attacker_plants.begin(), attacker_plants.end(), attacker_plant));
            delete attacker_plant;
            Tile *plant_tile = plant_tile_finder(attacker_plant);
            plant_tile->plant = NULL;
            plant_tile->is_occupied = false;
        }
        else if (is_zombie_towards(attacker_plant))
            attacker_plant->update(shots);
    }

    for (Sunflower *sunflower : sunflowers)
    {
        if (sunflower->is_dead())
        {
            sunflowers.erase(remove(sunflowers.begin(), sunflowers.end(), sunflower));
            delete sunflower;
            Tile *plant_tile = plant_tile_finder(sunflower);
            plant_tile->plant = NULL;
            plant_tile->is_occupied = false;
        }
        else
        {
            if (sunflower->has_new_sun())
            {
                produced_suns.push_back(new Sun(0));
                produced_suns[produced_suns.size() - 1]->set_position(sunflower->get_position());
                cout << "I HAVE NEW SUN" << endl;
            }
        }
    }

    for (Plant *wallnut : wallnuts)
    {
        if (wallnut->is_dead())
        {
            wallnuts.erase(remove(wallnuts.begin(), wallnuts.end(), wallnut));
            delete wallnut;
            Tile *plant_tile = plant_tile_finder(wallnut);
            plant_tile->plant = NULL;
            plant_tile->is_occupied = false;
        }
        // else
        // wallnut->update();
    }

    for (auto &row : shots)
        for (Shot *shot : row)
            shot->move();
}

void Field::tiles_init()
{
    for (int i = 0; i < tiles.size(); i++)
        tiles[i].resize(TILE_PER_ROW);

    for (int i = 0; i < tiles.size(); i++)
        for (int j = 0; j < tiles[i].size(); j++)
        {
            tiles[i][j].position = {TOP_LEFT_X + (TILE_WIDTH * j), TOP_LEFT_Y + (TILE_HEIGHT * i)};
            tiles[i][j].rect = IntRect(tiles[i][j].position.x, tiles[i][j].position.y, TILE_WIDTH, TILE_HEIGHT);
            tiles[i][j].row = i;
            tiles[i][j].col = j;
        }
}

vector<vector<Tile>> Field::get_tiles()
{
    return tiles;
}

bool Field::contains(Vector2i mouse_position)
{
    IntRect field_rect(TOP_LEFT_X, TOP_LEFT_Y, BOTTOM_RIGHT_X - TOP_LEFT_X, BOTTOM_RIGHT_Y - TOP_LEFT_Y);
    return field_rect.contains(mouse_position);
}

void Field::plant(string seed_name, Vector2i mouse_position)
{
    for (vector<Tile> &row : tiles)
        for (Tile &tile : row)
        {
            if (tile.rect.contains(mouse_position) && tile.is_occupied == false)
            {
                if (seed_name == "sunflower")
                    plant_sunflower(tile);
                else if (seed_name == "peashooter")
                    plant_peashooter(tile);
                else if (seed_name == "snowpea")
                    plant_snowpea(tile);
                else if (seed_name == "wallnut")
                    plant_wallnut(tile);
                else if (seed_name == "melonpult")
                {
                    // attacker_plants.push_back(new Melonpult());
                }
            }
        }
}

vector<int> Field::generate_random_number(int num)
{
    vector<int> rows = {0, 1, 2, 3, 4};
    auto rd = random_device{};
    auto rng = default_random_engine{rd()};
    shuffle(rows.begin(), rows.end(), rng);
    vector<int> out;
    for (int j = 0; j < num; j++)
    {
        out.push_back(rows[j]);
    }
    return out;
}
void Field::zombie_specifier(int row)
{
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    mt19937 gen(seed);
    uniform_int_distribution<int> dist(1, 20);
    int random = dist(gen);
    if (random < 20)
    {
        zombies[row].push_back(new Zombie(row, settings.zombie_settings[NORMAL].damage, settings.zombie_settings[NORMAL].hp, settings.zombie_settings[NORMAL].hit_rate, settings.zombie_settings[NORMAL].speed, "Zombie.png"));
    }
    else
    {
        zombies[row].push_back(new Zombie(row, settings.zombie_settings[GIANT].damage, settings.zombie_settings[GIANT].hp, settings.zombie_settings[GIANT].hit_rate, settings.zombie_settings[GIANT].speed, "giant.png"));
    }
}

void Field::update_zombies_count()
{
    static bool firstUpdate = true;
    static Time startTime;
    if (firstUpdate)
    {
        startTime = zombie_clock.getElapsedTime();
        firstUpdate = false;
    }

    Time time = zombie_clock.getElapsedTime() - startTime;
    float time_elapsed = time.asSeconds();
    if (time_elapsed >= wave_interval)
    {
        zombies_count += zombies_increase_rate;
        for (int i = 0; i < TILE_PER_COL; i++)
        {
            zombies_per_row[i] += (zombies_count / 5);
        }
        vector<int> rows = generate_random_number(zombies_count % 5);
        for (int i = 0; i < rows.size(); i++)
        {
            zombies_per_row[rows[i]]++;
        }
        // for (int i = 0; i < TILE_PER_COL; i++)
        // {
        //     cout << "ROW " << i << " : " << zombies_per_row[i] << endl;
        // }
        zombie_clock.restart();
        startTime = zombie_clock.getElapsedTime();
    }
}

void Field::zombie_spawner()
{
    static bool firstUpdate = true;
    static Time startTime;
    if (firstUpdate)
    {
        startTime = zombie_clock_2.getElapsedTime();
        firstUpdate = false;
    }
    Time time = zombie_clock_2.getElapsedTime() - startTime;
    float time_elapsed = time.asSeconds();
    if (time_elapsed > 1)
    {
        for (int i = 0; i < zombies_per_row.size(); i++)
        {
            if (zombies_per_row[i] != 0)
            {
                zombie_specifier(i);
                zombies_per_row[i]--;
            }
        }
        zombie_clock_2.restart();
        startTime = zombie_clock_2.getElapsedTime();
    }
}

void Field::zombie_mover()
{
    all_zombies_dead = true;
    zombies_passed_the_yard = false;
    for (int i = 0; i < zombies.size(); i++)
        for (int j = 0; j < zombies[i].size(); j++)
        {
            if (zombies[i][j]->is_dead == false)
                all_zombies_dead = false;
            zombies[i][j]->handle_intersection(tiles[i]);
            if (zombies[i][j]->is_passed_the_yard())
                zombies_passed_the_yard = true;
        }
}

void Field::plant_sunflower(Tile &tile)
{
    Sunflower *new_sunflower = new Sunflower(settings.plant_settings[SUNFLOWER].hit_rate, settings.plant_settings[SUNFLOWER].hp);
    sunflowers.push_back(new_sunflower);
    new_sunflower->set_position(tile.position);
    new_sunflower->set_row(tile.row);
    tile.is_occupied = true;
    tile.plant = new_sunflower;
}

void Field::plant_peashooter(Tile &tile)
{
    Peashooter *new_peashooter = new Peashooter(settings.plant_settings[PEASHOOTER].damage, settings.plant_settings[PEASHOOTER].hit_rate, settings.plant_settings[PEASHOOTER].speed, settings.plant_settings[PEASHOOTER].hp);
    attacker_plants.push_back(new_peashooter);
    new_peashooter->set_position(tile.position);
    new_peashooter->set_row(tile.row);
    tile.is_occupied = true;
    tile.plant = dynamic_cast<Plant *>(new_peashooter);
}

void Field::plant_snowpea(Tile &tile)
{
    Snowpea *new_snowpea = new Snowpea(settings.plant_settings[SNOWPEA].damage, settings.plant_settings[SNOWPEA].hit_rate, settings.plant_settings[SNOWPEA].speed, settings.plant_settings[SNOWPEA].hp);
    attacker_plants.push_back(new_snowpea);
    new_snowpea->set_position(tile.position);
    new_snowpea->set_row(tile.row);
    tile.is_occupied = true;
    tile.plant = new_snowpea;
}

void Field::plant_wallnut(Tile &tile)
{
    Plant *new_wallnut = new Plant(settings.plant_settings[WALLNUT].hp);
    new_wallnut->become_wallnut();
    wallnuts.push_back(new_wallnut);
    new_wallnut->set_position(tile.position);
    new_wallnut->set_row(tile.row);
    tile.is_occupied = true;
    tile.plant = new_wallnut;
}

void Field::tick()
{
    passed_time++;
    for (AttackerPlant *attacker_plant : attacker_plants)
        attacker_plant->tick();
    for (Sunflower *sunflower : sunflowers)
        sunflower->tick();
    for (Plant *wallnut : wallnuts)
        wallnut->tick();
    for (auto &row : zombies)
        for (Zombie *zombie : row)
            zombie->tick();
}

void Field::handle_intersections()
{
    for (int i = 0; i < shots.size(); i++)
        for (int j = 0; j < shots[i].size(); j++)
        {
            shots[i][j]->handle_intersection(zombies[i]);
            if (shots[i][j]->is_popped())
            {
                delete shots[i][j];
                shots[i].erase(shots[i].begin() + j);
                j--;
            }
        }
}

Tile *Field::plant_tile_finder(Plant *the_plant)
{
    for (vector<Tile> &row : tiles)
        for (Tile &tile : row)
            if (tile.plant == the_plant)
                return &tile;
    return NULL;
}

bool Field::is_zombie_towards(AttackerPlant *the_plant)
{
    for (Zombie *zombie : zombies[the_plant->get_row()])
        if (zombie->get_rect().left >= (the_plant->get_rect().left + the_plant->get_rect().width))
            return true;
    the_plant->reload_shots();
    return false;
}

void Field ::set_settings(Settings &_settings)
{
    settings = _settings;
    attack_time = settings.attack_time;
    wave_interval = settings.attack_wave_interval;
    zombies_count = settings.zombies_starting_count;
    zombies_increase_rate = settings.zombies_increase_rate;
    zombies_update_time = wave_interval;
}

bool Field::are_all_zombies_dead()
{
    return (all_zombies_dead && passed_time > attack_time);
}

bool Field::are_zombies_passed_the_yard()
{
    return zombies_passed_the_yard;
}

vector<Sun *> Field::get_produced_suns()
{
    return produced_suns;
}

void Field::delete_out_suns()
{
    for (int i = 0; i < produced_suns.size(); i++)
    {
        if (produced_suns[i]->is_out())
        {
            delete produced_suns[i];
            produced_suns.erase(produced_suns.begin() + i);
        }
    }
}