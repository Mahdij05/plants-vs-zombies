#include "../hpp/Seed.hpp"

Seed::Seed(string image_name, Vector2f position)
{
    texture.loadFromFile(PICS_PATH + image_name);
    sprite.setTexture(texture);
    sprite.setPosition(position);
}

void Seed::draw(RenderWindow &window)
{
    window.draw(sprite);
}

void Seed::select()
{
    is_selected = true;
}