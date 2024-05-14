#include "include.hpp"

#ifndef SETTINGS_HPP
#define SETTINGS_HPP

typedef struct PlantSettings
{
    int damage;
    int hp;
    int cool_down;
    int hit_rate;
    int speed;
    int price;
} PlantSettings;

typedef struct ZombieSettings
{
    int damage;
    int hp;
    int hit_rate;
    float speed;
} ZombieSettings;

typedef struct Settings
{
    PlantSettings plant_settings[NUM_OF_PLANTS_TYPE];
    ZombieSettings zombie_settings[NUM_OF_ZOMBIES_TYPE];
    int attack_time;
    int attack_wave_interval;
    int zombies_starting_count;
    int zombies_increase_rate;
    int sun_speed;
    int sun_interval;
} Settings;

#endif