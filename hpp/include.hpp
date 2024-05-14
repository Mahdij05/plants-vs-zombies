#include <iostream>
#include <vector>
#include <string>
#include <cassert>
#include <fstream>
#include <random>
#include <chrono>
#include <cmath>
#include <algorithm>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

using namespace std;
using namespace sf;

#ifndef INCLUDE_HPP
#define INCLUDE_HPP

const string PICS_PATH = "./files/pic/";
const string AUDIO_PATH = "./files/audio/";
const string FONTS_PATH = "./files/font/";
const string GAME_NAME = "Plants vs. Zombies";
const Vector2f SUNFLOWER_SEED_POS = {28, 132};
const Vector2f PEASHOOTER_SEED_POS = {28, 227};
const Vector2f SNOWPEA_SEED_POS = {28, 322};
const Vector2f WALLNUT_SEED_POS = {28, 416};
const Vector2f MELONPULT_SEED_POS = {28, 511};
const Vector2f SEED_SLOTS_POS = {11, 2};
const Vector2f PEASHOOTER_SHOT_OFFSET = {62, 4};
const Vector2f SUN_BOX_POS = {40, 90};
const Vector2f SLOTS_SHIFT = {6, 70};
const Vector2f CRAZY_DAVE_POS = {4, 36};
const Vector2f CRAZY_DAVE_QOUTE_POS = {237, 50};
const Vector2f GAME_OVER_POS = {252, 72};
const FloatRect SUN_LANDING_ZONE(13, 2, 46, 46);
const float SUNFLOWER_SCALE = 0.07;
const float BACKGROUND_SCALE = 1.4;
const float TOP_LEFT_X = 257;
const float TOP_LEFT_Y = 66;
const float BOTTOM_RIGHT_X = 991;
const float BOTTOM_RIGHT_Y = 561;
const float ZOMBIE_FROZEN_SPEED_RATIO = 0.5;
const int TILE_PER_COL = 5;
const int TILE_PER_ROW = 9;
const float TILE_WIDTH = (BOTTOM_RIGHT_X - TOP_LEFT_X) / (float)TILE_PER_ROW;
const float TILE_HEIGHT = (BOTTOM_RIGHT_Y - TOP_LEFT_Y) / (float)TILE_PER_COL;
const int MAX_FPS = 144;
const int WIDTH = 1024;
const int HEIGHT = 626;
const int NUM_OF_PLANTS_TYPE = 5;
const int ZOMBIE_SHIFT = 40;
const int NUM_OF_ZOMBIES_TYPE = 2;
const int SUNFLOWER = 0;
const int PEASHOOTER = 1;
const int SNOWPEA = 2;
const int WALLNUT = 3;
const int MELONPULT = 4;
const int NORMAL = 0;
const int GIANT = 1;
const int SUN_SHIFT = 100;
const int SUN_PRICE = 25;
const int COLLECTING_SUN_SPEED_RATIO = -7;
const int SUN_SPEED = 1;
const int FROZEN_PEA_IMPACT_DURATION = 3;
const int NOT_FROZEN = -1;

#endif