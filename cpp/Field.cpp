#include "../hpp/Field.hpp"

Field::Field()
{
    bg_texture.loadFromFile(PICS_PATH + "/background.png");
    bg_texture.setSmooth(true);
    bg_sprite.setTexture(bg_texture);
    bg_sprite.scale(1.4, 1.4);
}

void Field::draw_background(RenderWindow &window)
{
    window.draw(bg_sprite);
}