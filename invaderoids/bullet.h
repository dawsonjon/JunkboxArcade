#ifndef __BULLET_H__
#define __BULLET_H__

#include <cstdint>
// #include "game.h"

class c_game;

class c_bullet
{
public:
  int x, y;
  int dy;
  bool active;
  uint16_t color;
  c_game* game;

  c_bullet(c_game& game, int startX, int startY, int dirY, uint16_t c);
  void update();
  void draw();
};

#endif