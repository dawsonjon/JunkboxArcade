//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: asteroid.cpp
// description: Asteroid game object
// License: MIT
//

#include "bullet.h"
#include "invaderoids.h"
#include "images.h"

#include <cmath>

c_asteroid ::c_asteroid(c_game& game) : game(game)
{
  x = 0;
  y = 0;
  active = false;
  last_asteroid = 0;
}

void c_asteroid ::update()
{

  if (game.m_frame_count - last_asteroid > game.m_asteroid_interval) {
    x = rand() % game.m_width;
    dx = (int16_t)rand() % 3;
    y = 0;

    active = true;
    last_asteroid = game.m_frame_count;
    game.sound_generator.noises.emplace_back(2000, 4, 16, 1000, 1);
  }
  y += game.m_asteroid_speed;
  x += dx;
  if (y > game.m_height)
    active = false;
}

void c_asteroid ::draw()
{
  if (active) {
    game.m_frame_buffer.draw_image(
        x, y, 16, 16, game.m_frame_count & 0x8 ? (uint16_t*)fireball : (uint16_t*)fireball1);
  }
}

c_guardian ::c_guardian(c_game& game) : game(game)
{
  x = 0;
  y = 0;
  active = false;
  last_asteroid = 0;
}

void c_guardian ::update()
{

  if (!active && game.m_frame_count - last_asteroid > 10 * 5) {

    x = rand() % game.m_width;
    dx = (int16_t)rand() % 3;
    y = 0;

    active = true;
    last_asteroid = game.m_frame_count;
    game.sound_generator.noises.emplace_back(2000, 4, 16, 1000, 1);
  }
  y += 6;
  x += dx;
  if (y > game.m_height)
    active = false;
}

void c_guardian ::draw()
{
  if (active) {
    game.m_frame_buffer.draw_image(
        x, y, 16, 16, game.m_frame_count & 0x8 ? (uint16_t*)guardian1 : (uint16_t*)guardian2);
  } else if (explode_count) {
    const uint16_t* explosion[] = {explode2, explode2, explode1, explode1};
    game.m_frame_buffer.draw_image(x, y, 16, 12, explosion[explode_count - 1]);
    explode_count--;
  }
}

void c_guardian ::explode()
{
  explode_count = 4;
}

c_dive_bomber ::c_dive_bomber(c_game& game) : game(game)
{
  x = 0;
  y = 0;
  active = false;
  last_asteroid = 0;
}

void c_dive_bomber ::update()
{

  if (!active && game.m_frame_count - last_asteroid > game.m_dive_bomber_interval) {

    // pick an enemy at random
    int idx;
    for (uint8_t j = 0; j < 255; j++) {
      idx = rand() % game.m_enemies.size();
      if (game.m_enemies[idx].alive && game.m_enemies[idx].row == 2) {
        x = game.m_enemies[idx].x;
        y = game.m_enemies[idx].y;
        active = true;
        last_asteroid = game.m_frame_count;
        game.sound_generator.noises.emplace_back(2000, 4, 16, 1000, 1);
        break;
      }
    }
  }
  y += game.m_dive_bomber_speed;
  x = game.m_width / 2 + 20 * sin(3 * 2 * M_PI * y / game.m_height);
  if (y > game.m_height)
    active = false;
}

void c_dive_bomber ::explode()
{
  explode_count = 4;
}

void c_dive_bomber ::draw()
{
  if (active) {
    game.m_frame_buffer.draw_image(x, y, 16, 12,
                                   game.m_frame_count & 0x8 ? (uint16_t*)spawn : (uint16_t*)spawn1);
  } else if (explode_count) {
    const uint16_t* explosion[] = {explode2, explode2, explode1, explode1};
    game.m_frame_buffer.draw_image(x, y, 16, 12, explosion[explode_count - 1]);
    explode_count--;
  }
}
