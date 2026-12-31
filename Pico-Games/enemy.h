//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: enemy.h
// description: Enemy game object
// License: MIT
//

#ifndef __ENEMY_H__
#define __ENEMY_H__

#include <cstdint>

class c_game;
class c_enemy
{
public:
  int x, y;
  bool alive;
  int row;
  uint16_t score;
  c_game& game;
  uint8_t explode_count = 0;

  c_enemy(c_game& game, int startX, int startY, int r);
  void draw();
  void explode();
};

#endif