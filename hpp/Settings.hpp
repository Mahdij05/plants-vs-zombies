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
    int speed;
} ZombieSettings;

typedef struct Settings
{
    PlantSettings sunflower_settings;
    PlantSettings peashooter_settings;
    PlantSettings snowpea_settings;
    PlantSettings wallnut_settings;
    PlantSettings melonpult_settings;
    ZombieSettings zombie_settings;
    ZombieSettings giant_zombie_settings;
    int sun_speed;
    int sun_interval;
    int attack_total_time;
    int attack_period_time;
    int num_of_zombies_per_period;
    int zombies_increase_rate;
} Settings;

#endif