#include "../hpp/PeaShooter.hpp"

PeaShooter::PeaShooter() : AttackerPlant(damage, hit_rate, speed)
{
    have_snow_shot = false;
}