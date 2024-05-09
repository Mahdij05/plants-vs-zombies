#include "../hpp/Seed.hpp"

Seed::Seed(string _name, Vector2f position)
{
    name = _name;
    texture.loadFromFile(PICS_PATH + "seed/" + name + "_seed.png");
    sprite.setTexture(texture);
    sprite.setPosition(position);
}

Sprite Seed::get_sprite()
{
    return sprite;
}

string Seed::get_name()
{
    return name;
}

bool Seed::is_selected()
{
    return selected;
}

void Seed::draw(RenderWindow &window)
{
    window.draw(sprite);
}

bool Seed::contains(Vector2i mouse_position)
{
    Vector2f mouse_position_f(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y));
    return sprite.getGlobalBounds().contains(mouse_position_f);
}

void Seed::select()
{
    texture.loadFromFile(PICS_PATH + "seed/" + name + "_seed_selected.png");
    selected = true;
}

SeedSlots::SeedSlots()
    : seeds{Seed("sunflower", SUNFLOWER_SEED_POS),
            Seed("peashooter", PEASHOOTER_SEED_POS),
            Seed("snowpea", SNOWPEA_SEED_POS),
            Seed("wallnut", WALLNUT_SEED_POS),
            Seed("melonpult", MELONPULT_SEED_POS)},
      seed_selected(false)
{
    background_texture.loadFromFile(PICS_PATH + "seed/seed_slots.png");
    background_sprite.setTexture(background_texture);
    background_sprite.setPosition(SEED_SLOTS_POS);
}

void SeedSlots::draw(RenderWindow &window)
{
    window.draw(background_sprite);
    for (int i = 0; i < NUM_OF_PLANTS_TYPE; i++)
        seeds[i].draw(window);
}

void SeedSlots::select_seed(Vector2i mouse_position)
{
    for (int i = 0; i < NUM_OF_PLANTS_TYPE; i++)
        if (seeds[i].contains(mouse_position))
        {
            seeds[i].select();
            seed_selected = true;
            selected_seed_name = seeds[i].get_name();
        }
}

bool SeedSlots::contains(Vector2i mouse_position)
{
    Vector2f mouse_position_f(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y));
    return background_sprite.getGlobalBounds().contains(mouse_position_f);
}

string SeedSlots::get_selected_seed_name()
{
    return selected_seed_name;
}

bool SeedSlots::is_any_seed_selected()
{
    return seed_selected;
}