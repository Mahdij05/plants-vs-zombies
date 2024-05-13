#include "../hpp/Seed.hpp"

Seed::Seed(string _name, Vector2f position, int _cost)
{
    cost = _cost;
    name = _name;
    texture.loadFromFile(PICS_PATH + "seed/" + name + "_seed.png");
    sprite.setTexture(texture);
    sprite.setPosition(position);
    price_font.loadFromFile("files/font/hisfont.ttf");
    price_text.setFont(price_font);
    price_text.setString(to_string(cost));
    price_text.setPosition(sprite.getPosition().x + SLOTS_SHIFT.x, sprite.getPosition().y + SLOTS_SHIFT.y);
    price_text.setFillColor(Color ::Black);
    price_text.setCharacterSize(15);
}

Sprite Seed::get_sprite()
{
    return sprite;
}

string Seed::get_name()
{
    return name;
}

void Seed::draw(RenderWindow &window)
{
    window.draw(sprite);
    window.draw(price_text);
}

bool Seed::contains(Vector2i mouse_position)
{
    Vector2f mouse_position_f(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y));
    return sprite.getGlobalBounds().contains(mouse_position_f);
}

void Seed::select()
{
    texture.loadFromFile(PICS_PATH + "seed/" + name + "_seed_selected.png");
}

void Seed::deselect()
{
    texture.loadFromFile(PICS_PATH + "seed/" + name + "_seed.png");
}

int Seed ::get_cost()
{
    return cost;
}

SeedSlots::SeedSlots()
    : seeds{Seed("sunflower", SUNFLOWER_SEED_POS, 50),
            Seed("peashooter", PEASHOOTER_SEED_POS, 100),
            Seed("snowpea", SNOWPEA_SEED_POS, 175),
            Seed("wallnut", WALLNUT_SEED_POS, 50),
            Seed("melonpult", MELONPULT_SEED_POS, 300)},
      seed_selected(false)
{
    background_texture.loadFromFile(PICS_PATH + "seed/seed_slots.png");
    background_sprite.setTexture(background_texture);
    background_sprite.setPosition(SEED_SLOTS_POS);
    passed_time = 0;
    sun_supply = 50;
    sun_supply_font.loadFromFile(FONTS_PATH + "hisfont.ttf");
    sun_supply_text.setFont(sun_supply_font);
    sun_supply_text.setCharacterSize(20);
    sun_supply_text.setFillColor(sf ::Color ::Black);
    sun_supply_text.setPosition(SUN_BOX_POS.x, SUN_BOX_POS.y);
    sun_supply_text.setString(to_string(sun_supply));
    sun_supply_text.setStyle(Text::Bold);
}

void SeedSlots::draw(RenderWindow &window)
{
    window.draw(background_sprite);
    window.draw(sun_supply_text);
    for (int i = 0; i < NUM_OF_PLANTS_TYPE; i++)
        seeds[i].draw(window);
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

void SeedSlots::handle_mouse_press(Vector2i mouse_position)
{
    for (int i = 0; i < NUM_OF_PLANTS_TYPE; i++)
        if (seeds[i].contains(mouse_position))
        {
            if (seed_selected == false)
            {
                seeds[i].select();
                seed_selected = true;
                selected_seed_name = seeds[i].get_name();
            }
            else if (seeds[i].get_name() == selected_seed_name)
            {
                seeds[i].deselect();
                seed_selected = false;
                selected_seed_name = "";
            }
            else
            {
                find_seed_by_name(selected_seed_name)->deselect();
                seeds[i].select();
                seed_selected = true;
                selected_seed_name = seeds[i].get_name();
            }
        }
}

Seed *SeedSlots::find_seed_by_name(string seed_name)
{
    for (int i = 0; i < NUM_OF_PLANTS_TYPE; i++)
        if (seeds[i].get_name() == seed_name)
            return &seeds[i];
    return NULL;
}

void SeedSlots::tick()
{
    passed_time++;
}

void SeedSlots::gain_sun()
{
    sun_supply += SUN_PRICE;
    sun_supply_text.setString(to_string(sun_supply));
}

bool SeedSlots::has_sun_supply()
{
    Seed *seed = find_seed_by_name(selected_seed_name);
    if (seed != NULL)
    {
        int cost = seed->get_cost();
        if (cost <= sun_supply)
            return true;
        else
            return false;
    }
    else
        return false;
}

void SeedSlots::pay()
{
    int cost = find_seed_by_name(selected_seed_name)->get_cost();
    sun_supply -= cost;
    sun_supply_text.setString(to_string(sun_supply));
}