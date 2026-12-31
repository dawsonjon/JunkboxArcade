//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: asteroid.h
// description:Asteroid game object
// License: MIT
//

#ifndef __ASTEROID_H__
#define __ASTEROID_H__

#include <cstdint>
// #include "game.h"

class c_game;

class c_asteroid
{
public:
  uint16_t x, y;
  int16_t dx;
  bool active;
  uint32_t last_asteroid;
  c_game& game;

  c_asteroid(c_game& game);
  void update();
  void draw();
};

class c_guardian
{
public:
  uint16_t x, y;
  int16_t dx;
  bool active;
  uint32_t last_asteroid;
  c_game& game;
  uint8_t explode_count = 0;

  c_guardian(c_game& game);
  void explode();
  void update();
  void draw();
};

class c_dive_bomber
{
public:
  uint16_t x, y;
  int16_t dx;
  bool active;
  uint32_t last_asteroid;
  c_game& game;
  uint8_t explode_count = 0;

  c_dive_bomber(c_game& game);
  void explode();
  void update();
  void draw();
};

#endif