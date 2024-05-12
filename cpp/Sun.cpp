#include "../hpp/Sun.hpp"
Sun:: Sun()
{
    texture.loadFromFile(PICS_PATH + "sun.png");
    sprite.setTexture(texture);
}

void Sun:: fall(int speed)
{
    sprite.move(0,speed);
}
void Sun:: set_initial_position() 
{
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    mt19937 gen(seed);
    uniform_int_distribution<int> dist(TOP_LEFT_X, BOTTOM_RIGHT_X);
    sprite.setPosition(dist(gen), TOP_LEFT_Y - SUN_SHIFT);
}