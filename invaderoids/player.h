//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: player.h
// description: Player game object
// License: MIT
//

#ifndef __PLAYER_H__
#define __PLAYER_H__

#include <cstdint>
// #include "game.h"

class c_game;

class c_player
{
public:
  c_game& game;
  int x, y;
  int speed;
  uint8_t explode_count;

  c_player();
  void moveLeft();
  void moveRight();
  void draw();
  void explode();
  c_player(c_game& game);
};

#endif