//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: player.cpp
// description: Player game object
// License: MIT
//

#include "player.h"
#include "frame_buffer.h"
#include "invaderoids.h"
#include "images.h"

c_player ::c_player(c_game& game) : game(game)
{
  x = game.m_width / 2;
  y = game.m_height - PLAYER_HEIGHT;
  speed = 8;
  explode_count = 0;
}

void c_player ::moveLeft()
{
  if (x > 0)
    x -= speed;
}

void c_player ::moveRight()
{
  if (x < game.m_width - PLAYER_WIDTH)
    x += speed;
}

void c_player ::draw()
{
  game.m_frame_buffer.draw_image(x, y, 20, 30, (uint16_t*)player_sprite);
  if (explode_count) {
    const uint16_t* explosion[] = {explode2, explode1};
    game.m_frame_buffer.draw_image(x, y, 16, 12, explosion[explode_count - 1]);
    explode_count--;
  }
}

void c_player ::explode()
{
  explode_count = 2;
}
