//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2026
// filename: terrorform.cpp
// description: A simpe turns-based artillery game for the Pi Pico
// License: MIT
//

#include "terrorform.h"
#include "button.h"
#include "colours.h"
#include "fonts.h"
#include "frame_buffer.h"
#include "src/terror_form/explode1.h"
#include "src/terror_form/explode2.h"
#include "src/terror_form/fireball.h"
#include "src/terror_form/space_image.h"
#include "src/terror_form/tank_image.h"
#include "src/terror_form/terrain_image.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>

extern button button_left, button_right, button_up, button_down;
extern c_frame_buffer frame_buffer;
extern void write_image();
extern uint32_t get_millis();
extern bool is_touched();

static constexpr float PI = 3.14159265f;

c_terror_form::c_terror_form()
{
}

struct s_star
{
  int x;
  int y;
  float brightness;
};
s_star stars[100];

void c_terror_form::init()
{
  memset(m_terrain, 0, sizeof(m_terrain));

  tanks[0] = {35, 180, 45, 80, 100};
  tanks[1] = {285, 180, 45, 80, 100};

  shell.active = false;

  current_player = 0;
  state = PLAYER_AIM;
  generate_terrain();

  for (int i = 0; i < 100; i++) {
    stars[i].x = rand() % 320;
    stars[i].y = rand() % 240;
  }
}

void c_terror_form::generate_terrain()
{
  int y = 100;
  float phase = 0.0f;
  float phase2 = 2.0f * M_PI * (float)rand() / (float)RAND_MAX;
  float phase3 = 2.0f * M_PI * (float)rand() / (float)RAND_MAX;
  float phase4 = 2.0f * M_PI * (float)rand() / (float)RAND_MAX;
  for (int x = 0; x < SCREEN_W; x++) {
    y = 140.0f - 60.0f * sinf(x * M_PI / SCREEN_W);
    y += 10.0f * sinf(phase2 + (2 * x * M_PI / SCREEN_W));
    y += 5.0f * sinf(phase3 + (4 * x * M_PI / SCREEN_W));
    y += 2.0f * sinf(phase4 + (8 * x * M_PI / SCREEN_W));
    y = std::clamp(y, 60, 239);
    m_terrain[x] = y;

    if (x == tanks[0].x)
      tanks[0].y = y;
    if (x == tanks[1].x)
      tanks[1].y = y;
  }
}

void c_terror_form::adjust_angle(float amount)
{
  if (state != PLAYER_AIM)
    return;

  tanks[current_player].angle += amount;

  if (tanks[current_player].angle < 0)
    tanks[current_player].angle = 0;

  if (tanks[current_player].angle > 180)
    tanks[current_player].angle = 180;
}

void c_terror_form::adjust_power(float amount)
{
  if (state != PLAYER_AIM)
    return;

  tanks[current_player].power += amount;

  if (tanks[current_player].power < 10)
    tanks[current_player].power = 10;

  if (tanks[current_player].power > 200)
    tanks[current_player].power = 200;
}

void c_terror_form::fire()
{
  if (state != PLAYER_AIM)
    return;

  float angle = tanks[current_player].angle * PI / 180.0f;
  float power = tanks[current_player].power;

  s_tank& tank = tanks[current_player];

  shell.x = tank.x;
  shell.y = tank.y;

  shell.vx = cosf(angle) * power;
  shell.vy = -sinf(angle) * power;

  // Player 1 fires left
  if (current_player == 1)
    shell.vx = -shell.vx;

  shell.active = true;

  state = PROJECTILE_FLIGHT;
}

void c_terror_form::update_projectile(float dt)
{
  if (!shell.active)
    return;

  shell.x += shell.vx * dt;
  shell.y += shell.vy * dt;

  shell.vy += GRAVITY * dt;

  // Check whether shell has left the screen
  if (shell.x < 0 || shell.x >= SCREEN_W || shell.y >= SCREEN_H) {
    shell.active = false;
    state = PLAYER_SWITCH;
    return;
  }

  // Terrain collision
  if (check_terrain_collision(shell.x, shell.y)) {
    explode(shell.x, shell.y);
    return;
  }

  // Tank collision
  if (check_tank_collision(shell.x, shell.y)) {
    explode(shell.x, shell.y);
    return;
  }
}

bool c_terror_form::check_terrain_collision(float x, float y)
{
  int ix = (int)x;

  if (ix < 0 || ix >= SCREEN_W)
    return false;

  return y >= m_terrain[ix];
}

bool c_terror_form::check_tank_collision(float x, float y)
{
  float dx = x - tanks[!current_player].x;
  float dy = y - tanks[!current_player].y;

  if (dx * dx + dy * dy < 12 * 12) {
    tanks[!current_player].health -= 25;
    return true;
  }

  return false;
}

void c_terror_form::explode(float x, float y)
{

  shell.active = false;

  state = ANIMATE_EXPLODE;
}

void c_terror_form::switch_player()
{
  current_player = 1 - current_player;

  state = PLAYER_AIM;
}

void c_terror_form::check_game_over()
{
  if (tanks[0].health <= 0 || tanks[1].health <= 0) {
    state = GAME_OVER;
  }
}

bool c_terror_form::update(uint32_t elapsed_ms)
{
  float dt = elapsed_ms / 1000.0f;

  switch (state) {
  case PLAYER_AIM:
    return true;

  case PROJECTILE_FLIGHT:
    update_projectile(dt);
    return true;

  case ANIMATE_EXPLODE:
    return true;

  case PLAYER_SWITCH:
    check_game_over();

    if (state != GAME_OVER)
      switch_player();
    return true;

  case GAME_OVER:
    return false;
  }

  return true;
}

void c_terror_form::draw_terrain()
{
  for (int x = 0; x < SCREEN_W; x++) {
    for (int y = m_terrain[x]; y < 240; y++) {
      uint8_t colour = terrain_image[y][x];
      uint16_t pixel = terrain_image_palette[colour];
      frame_buffer.set_pixel(x, y, pixel);
    }
  }
}

void c_terror_form::draw_tank(const s_tank& tank, int player)
{
  int xi = 20.0f * cosf(M_PI * tank.angle / 180.0f);
  int yi = -20.0f * sinf(M_PI * tank.angle / 180.0f);
  if (player)
    xi = -xi;
  frame_buffer.draw_line(tank.x, tank.y, tank.x + xi, tank.y + yi, COLOUR_RED);

  for (int yy = 0; yy < TANK_IMAGE_HEIGHT; yy++) {
    for (int xx = 0; xx < TANK_IMAGE_WIDTH; xx++) {
      uint16_t pixel = tank_image_palette[tank_image[yy][xx]];
      if (pixel != 0xffff) {
        int screen_y = std::clamp(tank.y + yy - TANK_IMAGE_HEIGHT / 2, 0.0f, 239.0f);
        int screen_x = std::clamp(tank.x + xx - TANK_IMAGE_WIDTH / 2, 0.0f, 319.0f);
        frame_buffer.set_pixel(screen_x, screen_y, pixel);
      }
    }
  }
}

void c_terror_form::draw_projectile()
{
  if (!shell.active)
    return;
  for (int yy = 0; yy < FIREBALL_HEIGHT; yy++) {
    for (int xx = 0; xx < FIREBALL_WIDTH; xx++) {
      uint16_t pixel = fireball_palette[fireball[yy][xx]];
      if (pixel)
        frame_buffer.set_pixel(shell.x + xx, shell.y + yy, pixel);
    }
  }
}

void c_terror_form::draw_explosion()
{

  static int count = 4;
  if (state == ANIMATE_EXPLODE) {
    if (count > 2) {
      for (int yy = 0; yy < EXPLODE1_HEIGHT; yy++) {
        for (int xx = 0; xx < EXPLODE1_WIDTH; xx++) {
          uint16_t pixel = explode1_palette[explode1[yy][xx]];
          int dx = std::clamp(shell.x + xx, 0.0f, 319.0f);
          int dy = std::clamp(shell.y + yy, 0.0f, 239.0f);
          if (pixel)
            frame_buffer.set_pixel(dx, dy, pixel);
        }
      }
    } else if (count > 0) {
      for (int yy = 0; yy < EXPLODE2_HEIGHT; yy++) {
        for (int xx = 0; xx < EXPLODE2_WIDTH; xx++) {
          uint16_t pixel = explode2_palette[explode2[yy][xx]];
          int dx = std::clamp(shell.x + xx, 0.0f, 319.0f);
          int dy = std::clamp(shell.y + yy, 0.0f, 239.0f);
          if (pixel)
            frame_buffer.set_pixel(dx, dy, pixel);
        }
      }
    } else {
      constexpr int RADIUS = 20;

      for (int ix = 0; ix < SCREEN_W; ix++) {
        float dx = ix - shell.x;

        if (dx * dx > RADIUS * RADIUS)
          continue;

        float dy = sqrtf(RADIUS * RADIUS - dx * dx);

        int top = (int)(shell.y - dy);
        int bottom = (int)(shell.y + dy);
        top = std::clamp(top, 0, 239);
        bottom = std::clamp(bottom, 0, 239);

        // Lower the terrain surface where
        // the explosion intersects the ground.
        if (bottom >= m_terrain[ix]) {
          m_terrain[ix] = (uint8_t)bottom;
        }
      }
      count = 8;
      state = PLAYER_SWITCH;
    }
    count--;
  }
}

void c_terror_form::draw_HUD()
{

  char buffer[50];

  if (current_player) {
    snprintf(buffer, 50, "Player: %u\n", current_player + 1);
    frame_buffer.draw_string(220, 10, font_8x5, buffer, COLOUR_WHITE);
    snprintf(buffer, 50, "Health: %u\n", tanks[current_player].health);
    frame_buffer.draw_string(220, 20, font_8x5, buffer, COLOUR_WHITE);
    snprintf(buffer, 50, "Power: %.0f\n", tanks[current_player].power);
    frame_buffer.draw_string(220, 30, font_8x5, buffer,
                             selection == 1 ? COLOUR_AQUA : COLOUR_WHITE);
    snprintf(buffer, 50, "Angle: %.0f\n", tanks[current_player].angle);
    frame_buffer.draw_string(220, 40, font_8x5, buffer,
                             selection == 0 ? COLOUR_AQUA : COLOUR_WHITE);
    frame_buffer.draw_string(220, 50, font_8x5, "Quit",
                             selection == 2 ? COLOUR_AQUA : COLOUR_WHITE);

    snprintf(buffer, 50, "Player: %u\n", !current_player + 1);
    frame_buffer.draw_string(10, 10, font_8x5, buffer, COLOUR_GREY);
    snprintf(buffer, 50, "Health: %u\n", tanks[!current_player].health);
    frame_buffer.draw_string(10, 20, font_8x5, buffer, COLOUR_GREY);
    snprintf(buffer, 50, "Power: %.0f\n", tanks[!current_player].power);
    frame_buffer.draw_string(10, 30, font_8x5, buffer, COLOUR_GREY);
    snprintf(buffer, 50, "Angle: %.0f\n", tanks[!current_player].angle);
    frame_buffer.draw_string(10, 40, font_8x5, buffer, COLOUR_GREY);
  } else {
    snprintf(buffer, 50, "Player: %u\n", current_player + 1);
    frame_buffer.draw_string(10, 10, font_8x5, buffer, COLOUR_WHITE);
    snprintf(buffer, 50, "Health: %u\n", tanks[current_player].health);
    frame_buffer.draw_string(10, 20, font_8x5, buffer, COLOUR_WHITE);
    snprintf(buffer, 50, "Power: %.0f\n", tanks[current_player].power);
    frame_buffer.draw_string(10, 30, font_8x5, buffer, selection == 1 ? COLOUR_AQUA : COLOUR_WHITE);
    snprintf(buffer, 50, "Angle: %.0f\n", tanks[current_player].angle);
    frame_buffer.draw_string(10, 40, font_8x5, buffer, selection == 0 ? COLOUR_AQUA : COLOUR_WHITE);
    frame_buffer.draw_string(10, 50, font_8x5, "Quit", selection == 2 ? COLOUR_AQUA : COLOUR_WHITE);

    snprintf(buffer, 50, "Player: %u\n", !current_player + 1);
    frame_buffer.draw_string(220, 10, font_8x5, buffer, COLOUR_GREY);
    snprintf(buffer, 50, "Health: %u\n", tanks[!current_player].health);
    frame_buffer.draw_string(220, 20, font_8x5, buffer, COLOUR_GREY);
    snprintf(buffer, 50, "Power: %.0f\n", tanks[!current_player].power);
    frame_buffer.draw_string(220, 30, font_8x5, buffer, COLOUR_GREY);
    snprintf(buffer, 50, "Angle: %.0f\n", tanks[!current_player].angle);
    frame_buffer.draw_string(220, 40, font_8x5, buffer, COLOUR_GREY);
  }
}

void c_terror_form::draw()
{

  for (int yy = 0; yy < 240; yy++) {
    for (int xx = 0; xx < 320; xx++) {
      frame_buffer.set_pixel(xx, yy, space_image_palette[space_image[yy][xx]]);
    }
  }
  for (int i = 0; i < 100; i++) {
    if (((rand() >> 2) & 0xff) == 0) {
      stars[i].brightness = 1.0f;
    }
    frame_buffer.set_pixel(stars[i].x, stars[i].y, COLOUR_WHITE, 127 + stars[i].brightness * 127);
    stars[i].brightness *= 0.9;
  }

  draw_terrain();
  draw_tank(tanks[0], 0);
  draw_tank(tanks[1], 1);
  draw_projectile();
  draw_explosion();
  draw_HUD();
}

static void wait_touch_release()
{
  uint32_t last_touch = get_millis();
  while (1) {
    if (is_touched()) {
      last_touch = get_millis();
    } else if (get_millis() - last_touch > 100)
      return;
  }
}

void draw_game_over(int player)
{
  char message[] = "Game Over";
  int width = strlen(message) * 12;
  int height = 16;
  int x = (320 - width) / 2;
  int y = (240 - height) / 2;
  frame_buffer.draw_string(x, y, font_16x12, message, COLOUR_WHITE);
  snprintf(message, 20, "Player %u wins!!!", player);
  width = strlen(message) * 12;
  height = 16;
  x = (320 - width) / 2;
  y = (240 - height) / 2;
  y += 20;
  frame_buffer.draw_string(x, y, font_16x12, message, COLOUR_WHITE);
  write_image();

  while (1) {
    if (button_up.is_pressed())
      return;
    if (button_down.is_pressed())
      return;
    if (button_left.is_pressed())
      return;
    if (button_right.is_pressed())
      return;
    if (is_touched()) {
      wait_touch_release();
      return;
    }
  }
}

void c_terror_form::play(const char player[], s_terror_settings& settings)
{
  init();
  uint32_t last_update = get_millis();
  while (1) {
    uint32_t elapsed = get_millis() - last_update;

    last_update = get_millis();
    if (selection == 0) {
      if (button_right.is_pressed() || button_right.is_held())
        adjust_angle(1);
      if (button_left.is_pressed() || button_left.is_held())
        adjust_angle(-1);
    }
    if (selection == 1) {
      if (button_right.is_pressed() || button_right.is_held())
        adjust_power(1);
      if (button_left.is_pressed() || button_left.is_held())
        adjust_power(-1);
    }
    if (selection == 2) {
      if (button_right.is_pressed() || button_right.is_held())
        return;
      if (button_left.is_pressed() || button_left.is_held())
        return;
    }

    if (button_down.is_pressed() || button_down.is_held())
      selection++;
    if (selection > 2)
      selection = 0;
    if (button_up.is_pressed() || button_up.is_held())
      fire();

    if (!update(elapsed))
      break;
    draw();
    write_image();
  }

  draw_game_over(current_player + 1);
}
