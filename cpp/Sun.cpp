#include "../hpp/Sun.hpp"
Sun::Sun(int _speed)
{
    texture.loadFromFile(PICS_PATH + "sun.png");
    sprite.setTexture(texture);
    set_initial_position();
    speed_y = _speed;
    speed_x = 0;
    is_collected=false;
}

void Sun::fall()
{
    sprite.move(speed_x, speed_y);
}
void Sun::set_initial_position()
{
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    mt19937 gen(seed);
    uniform_int_distribution<int> dist(TOP_LEFT_X, BOTTOM_RIGHT_X);
    sprite.setPosition(dist(gen) - SUN_SHIFT, TOP_LEFT_Y - SUN_SHIFT);
}

void Sun::draw(RenderWindow &window)
{
    window.draw(sprite);
}

bool Sun ::is_out()
{
    if (SUN_LANDING_ZONE.intersects(sprite.getGlobalBounds()))
        return true;
    if (sprite.getPosition().y > BOTTOM_RIGHT_Y + SUN_SHIFT)
        return true;
    else if (sprite.getPosition().y < TOP_LEFT_Y - SUN_SHIFT)
        return true;
    else
        return false;
}

bool Sun::contains(Vector2i mouse_position)
{
    Vector2f mouse_position_f(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y));
    return sprite.getGlobalBounds().contains(mouse_position_f);
}

void Sun::reverse_speed()
{
    Vector2f landing_zone = {SUN_LANDING_ZONE.left, SUN_LANDING_ZONE.top};
    double speed_ratio = abs(sprite.getPosition().x - landing_zone.x) / abs(sprite.getPosition().y - landing_zone.y);
    speed_y = COLLECTING_SUN_SPEED_RATIO * speed_y / (sqrt(speed_ratio * speed_ratio + 1));
    speed_x = speed_ratio * speed_y;
}

void Sun:: set_position(Vector2f pos)
{
    sprite.setPosition(pos);
}

void Sun :: collect_sun()
{
    Vector2f landing_zone = {SUN_LANDING_ZONE.left, SUN_LANDING_ZONE.top};
    double speed_ratio = abs(sprite.getPosition().x - landing_zone.x) / abs(sprite.getPosition().y - landing_zone.y);
    speed_y = COLLECTING_SUN_SPEED_RATIO * SUN_SPEED / (sqrt(speed_ratio * speed_ratio + 1));
    speed_x = speed_ratio * speed_y;

}

void Sun:: become_collected()
{
    is_collected=true;
}
bool Sun:: has_collected()
{
    return is_collected;

}