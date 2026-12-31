//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: bullet.cpp
// description: Bullet game object
// License: MIT
//

#include "bullet.h"
#include "invaderoids.h"

c_bullet ::c_bullet(c_game& game, int startX, int startY, int dirY, uint16_t c) : game(&game)
{
  x = startX;
  y = startY;
  dy = dirY;
  active = true;
  color = c;
}

void c_bullet ::update()
{
  y += dy;
  if (y < 0 || y > game->m_height)
    active = false;
}

void c_bullet ::draw()
{
  if (active) {
    game->m_frame_buffer.fill_rect(x, y, 2, 4, color);
  }
}
