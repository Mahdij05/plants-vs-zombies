#include "../hpp/Peashooter.hpp"

Peashooter::Peashooter(int damage, int hit_rate, int speed) : AttackerPlant(damage, hit_rate, speed)
{
    texture.loadFromFile(PICS_PATH + "seed/peashooter_seed.png");
    sprite.setTexture(texture);
}

void Peashooter::shoot(vector<Shot *> shots)
{
    Vector2f shot_position = {sprite.getPosition().x, sprite.getPosition().y};
    shots.push_back(new Pea(damage, speed, shot_position));
}