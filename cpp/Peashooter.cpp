#include "../hpp/Peashooter.hpp"

Peashooter::Peashooter(int damage, int hit_rate, int speed) : AttackerPlant(damage, hit_rate, speed)
{
    texture.loadFromFile(PICS_PATH + "peashooter.png");
    sprite.setTexture(texture);
}

void Peashooter::shoot(vector<Shot *> &shots)
{
    Vector2f shot_position = {sprite.getPosition().x + PEASHOOTER_SHOT_OFFSET.x, sprite.getPosition().y + PEASHOOTER_SHOT_OFFSET.y};
    shots.push_back(new Pea(damage, speed, shot_position));
}

Snowpea::Snowpea(int damage, int hit_rate, int speed) : AttackerPlant(damage, hit_rate, speed)
{
    texture.loadFromFile(PICS_PATH + "snowpea.png");
    sprite.setTexture(texture);
}

void Snowpea::shoot(vector<Shot *> &shots)
{
    Vector2f shot_position = {sprite.getPosition().x, sprite.getPosition().y};
    shots.push_back(new SnowpeaShot(damage, speed, shot_position));
}