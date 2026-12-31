//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2026
// filename: snake.cpp
// description: A simpe implementation of snake for the Pi Pico
// License: MIT
//

#include "snake.h"
#include "button.h"
#include "colours.h"
#include "fonts.h"
#include "frame_buffer.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

extern button button_left, button_right, button_up, button_down;
extern c_frame_buffer frame_buffer;
extern void write_image();
extern uint32_t get_millis();
extern bool is_touched();

c_snake::c_snake()
{
}

void c_snake::init()
{
  length = 3;

  snake[0] = {10, 7};
  snake[1] = {9, 7};
  snake[2] = {8, 7};

  direction = RIGHT;
  next_direction = RIGHT;

  score = 0;
  level = 0;
  game_over = false;

  move_timer = 0;
  move_interval = 200;

  spawn_food();
}

bool c_snake::update(uint32_t elapsed_ms)
{
  if (game_over)
    return false;

  move_timer += elapsed_ms;

  if (move_timer >= move_interval) {
    move_timer -= move_interval;
    move();
  }
  return true;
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

void high_score_screen(s_snake_settings& settings)
{

  frame_buffer.clear(COLOUR_BLACK);
  frame_buffer.draw_string(94, 0, font_16x12, "High Scores", COLOUR_CYAN);

  uint16_t x = 30;
  for (int idx = 0; idx < 10; idx++) {
    char buffer[27];
    snprintf(buffer, 27, "%-10s %5u\n", settings.scores[idx].player, settings.scores[idx].score);
    frame_buffer.draw_string(8, x, font_16x12, buffer, COLOUR_BLUE);
    x += 20;
  }
  write_image();

  while (!(button_up.is_pressed() || button_down.is_pressed() || is_touched())) {
  }
  wait_touch_release();
}

void draw_game_over()
{
  const char message[] = "Game Over";
  int width = strlen(message) * 12;
  int height = 16;
  int x = (320 - width) / 2;
  int y = (240 - height) / 2;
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

void c_snake::play(const char player[], s_snake_settings& settings)
{
  init();
  uint32_t last_update = get_millis();
  while (1) {
    uint32_t elapsed = get_millis() - last_update;

    last_update = get_millis();
    if (button_up.is_pressed() || button_up.is_held())
      next_direction = static_cast<e_direction>((direction + 1) & 3);
    if (button_down.is_pressed() || button_down.is_held())
      next_direction = static_cast<e_direction>((direction - 1) & 3);
    if (!update(elapsed))
      break;
    draw();
    write_image();
  }
  for (int idx = 0; idx < 10; idx++) {
    if (score > settings.scores[idx].score) {
      for (int cpy = idx; cpy < 9; cpy++) {
        settings.scores[cpy + 1] = settings.scores[cpy];
      }
      settings.scores[idx].score = score;
      strcpy(settings.scores[idx].player, player);
      break;
    }
  }
  draw_game_over();
  high_score_screen(settings);
}

void c_snake::move()
{
  direction = next_direction;

  s_position new_head = snake[0];

  switch (direction) {
  case UP:
    new_head.y--;
    break;
  case RIGHT:
    new_head.x++;
    break;
  case DOWN:
    new_head.y++;
    break;
  case LEFT:
    new_head.x--;
    break;
  }

  // Check collision with walls or body
  if (check_collision(new_head)) {
    game_over = true;
    return;
  }

  // Move body
  for (int i = length - 1; i > 0; i--) {
    snake[i] = snake[i - 1];
  }

  snake[0] = new_head;

  // Check for food
  if (new_head.x == food.x && new_head.y == food.y) {
    eat_food();
  }
}

bool c_snake::check_collision(s_position p)
{
  // Wall collision
  if (p.x < 0 || p.x >= GRID_W || p.y < 0 || p.y >= GRID_H) {
    return true;
  }

  // Body collision
  for (int i = 0; i < length; i++) {
    if (snake[i].x == p.x && snake[i].y == p.y) {
      return true;
    }
  }

  return false;
}

void c_snake::spawn_food()
{

  while (1) {
    food.x = rand() % GRID_W;
    food.y = rand() % GRID_H;

    bool is_snake = false;
    for (int i = 0; i < length; i++) {
      if (snake[i].x == food.x && snake[i].y == food.y) {
        is_snake = true;
        continue;
      }
    }
    if (!is_snake)
      break;
  }
}

void c_snake::eat_food()
{
  if (length < MAX_LENGTH) {
    snake[length] = snake[length - 1];
    length++;
  }

  score += 10;
  level += 1;

  // Increase speed gradually
  if (move_interval > 60)
    move_interval -= 5;

  spawn_food();
}

static void outline(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
  frame_buffer.draw_line(x - 1, y - 1, x + w, y - 1, COLOUR_BLACK, 128); // top
  frame_buffer.draw_line(x - 1, y - 1, x - 1, y + h, COLOUR_BLACK, 128); // left
  frame_buffer.draw_line(x + w, y - 1, x + w, y + h, COLOUR_WHITE, 128); // right
  frame_buffer.draw_line(x - 1, y + h, x + w, y + h, COLOUR_WHITE, 128); // bottom
}

static void draw_score(int score)
{
  char message[20];

  snprintf(message, 20, "Score");
  int width = strlen(message) * 6;
  int x = 220 + ((100 - width) / 2);
  int y = 40;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);

  snprintf(message, 20, "%u", score);
  width = strlen(message) * 6;
  x = 220 + ((100 - width) / 2);
  y = 55;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);
}

static void draw_level(int level)
{
  char message[20];

  snprintf(message, 20, "Level");
  int width = strlen(message) * 6;
  int x = 220 + ((100 - width) / 2);
  int y = 80;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);

  snprintf(message, 20, "%u", level);
  width = strlen(message) * 6;
  x = 220 + ((100 - width) / 2);
  y = 95;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);
}

void c_snake::draw()
{
  // Clear playfield
  frame_buffer.clear(COLOUR_GREY);
  frame_buffer.fill_rect(OFFSET_X, OFFSET_Y, GRID_W * CELL_SIZE, GRID_H * CELL_SIZE, COLOUR_BLACK);
  outline(OFFSET_X, OFFSET_Y, GRID_W * CELL_SIZE, GRID_H * CELL_SIZE);

  // Draw snake
  for (int i = 0; i < length; i++) {
    draw_cell(snake[i].x, snake[i].y, COLOUR_GREEN);
  }

  // Draw food
  draw_cell(food.x, food.y, COLOUR_RED);
  draw_score(score);
  draw_level(level);
}

void c_snake::draw_cell(int x, int y, uint16_t colour)
{
  frame_buffer.fill_circle(OFFSET_X + x * CELL_SIZE + CELL_SIZE / 2,
                           OFFSET_Y + y * CELL_SIZE + CELL_SIZE / 2, CELL_SIZE / 2, colour);
}
