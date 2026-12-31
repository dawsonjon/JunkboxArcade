//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: enemy.cpp
// description: enemy game object
// License: MIT
//

#include "enemy.h"
#include "images.h"
#include "invaderoids.h"

c_enemy ::c_enemy(c_game& game, int startX, int startY, int r) : game(game)
{
  x = startX;
  y = startY;
  alive = true;
  row = r;
  uint8_t scores[] = {30, 20, 10};
  score = scores[row % 3];
}

void c_enemy ::draw()
{
  if (alive) {

    switch (row % 3) {
    case 0:
      game.m_frame_buffer.draw_image(
          x, y, 16, 12, game.m_frame_count & 0x8 ? (uint16_t*)alien1 : (uint16_t*)alien2);
      break;

    case 1:
      game.m_frame_buffer.draw_image(
          x, y, 16, 12, game.m_frame_count & 0x8 ? (uint16_t*)alien3 : (uint16_t*)alien4);
      break;

    case 2:
      game.m_frame_buffer.draw_image(
          x, y, 16, 12, game.m_frame_count & 0x8 ? (uint16_t*)alien5 : (uint16_t*)alien6);
      break;
    }

  } else if (explode_count) {
    const uint16_t* explosion[] = {explode2, explode2, explode1, explode1};
    game.m_frame_buffer.draw_image(x, y, 16, 12, explosion[explode_count - 1]);
    explode_count--;
  }
}

void c_enemy ::explode()
{
  explode_count = 4;
}
