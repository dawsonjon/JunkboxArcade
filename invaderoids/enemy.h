#ifndef __ENEMY_H__
#define __ENEMY_H__

#include <cstdint>

#include "pico/stdlib.h"
#include "pico/time.h"

class c_game;

class c_enemy
{
  public:
    int x, y;
    bool alive;
    int row;
    absolute_time_t lastAnimation;
    bool animToggle = false;
    uint16_t score;
    c_game &game;
    uint8_t explode_count = 0;
    
    c_enemy(c_game &game, int startX, int startY, int r);
    void draw();
    void explode();

};

#endif