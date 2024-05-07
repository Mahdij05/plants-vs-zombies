#include "../hpp/Peashooter.hpp"

Peashooter::Peashooter() : AttackerPlant(damage, hit_rate, speed)
{
    have_snow_shot = false;
}