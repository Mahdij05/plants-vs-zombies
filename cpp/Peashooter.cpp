#include "../hpp/Peashooter.hpp"

Peashooter::Peashooter(int damage, int hit_rate, int speed, int hp) : AttackerPlant(damage, hit_rate, speed, hp)
{
    texture.loadFromFile(PICS_PATH + "peashooter.png");
    sprite.setTexture(texture);
}

void Peashooter::shoot(vector<vector<Shot *>> &shots)
{
    Vector2f shot_position = {sprite.getPosition().x + PEASHOOTER_SHOT_OFFSET.x, sprite.getPosition().y + PEASHOOTER_SHOT_OFFSET.y};
    shots[row].push_back(new Pea(damage, speed, shot_position));
}

Snowpea::Snowpea(int damage, int hit_rate, int speed, int hp) : AttackerPlant(damage, hit_rate, speed, hp)
{
    texture.loadFromFile(PICS_PATH + "snowpea.png");
    sprite.setTexture(texture);
}

void Snowpea::shoot(vector<vector<Shot *>> &shots)
{
    Vector2f shot_position = {sprite.getPosition().x, sprite.getPosition().y};
    shots[row].push_back(new SnowpeaShot(damage, speed, shot_position));
}