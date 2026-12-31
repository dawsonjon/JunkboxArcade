//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2026
// filename: tetris.cpp
// description: A simpe implementation of tetris for the Pi Pico
// License: MIT
//

#include "tetris.h"
#include "button.h"
#include "colours.h"
#include "fonts.h"
#include "frame_buffer.h"
#include <algorithm>
#include <cstdio>
#include <ctime>

extern button button_left, button_right, button_up, button_down;
extern c_frame_buffer frame_buffer;
extern void write_image();
extern uint32_t get_millis();
extern bool is_touched();

uint16_t palette[] = {COLOUR_BLACK,  COLOUR_BLUE, COLOUR_GREEN, COLOUR_PURPLE,
                      COLOUR_ORANGE, COLOUR_RED,  COLOUR_WHITE, COLOUR_YELLOW};
void c_tetris::update_input()
{
  if (button_left.is_pressed() || button_left.is_held()) {
    s_piece test = m_current_piece;
    test.x--;
    if (!check_collision(test))
      m_current_piece.x--;
  }
  if (button_right.is_pressed() || button_right.is_held()) {
    s_piece test = m_current_piece;
    test.x++;
    if (!check_collision(test))
      m_current_piece.x++;
  }
  if (button_up.is_pressed() || button_up.is_held()) {
    s_piece test = m_current_piece;
    test.rotation = (test.rotation + 1) % 4;
    if (!check_collision(test))
      m_current_piece.rotation = test.rotation;
  }
  if (button_down.is_pressed() || button_down.is_held()) {
    s_piece test = m_current_piece;
    test.y++;
    if (!check_collision(test))
      m_current_piece.y++;
    else
      lock_piece();
  }
}

static void draw_block(int x, int y, uint8_t colour)
{
  frame_buffer.fill_rect(x, y, BLOCK_SIZE, BLOCK_SIZE, palette[colour]);
  if (colour) {
    frame_buffer.draw_line(x, y, x + BLOCK_SIZE - 1, y, COLOUR_WHITE, 128);
    frame_buffer.draw_line(x, y, x, y + BLOCK_SIZE - 1, COLOUR_WHITE, 128);
    frame_buffer.draw_line(x + BLOCK_SIZE - 1, y, x + BLOCK_SIZE - 1, y + BLOCK_SIZE - 1,
                           COLOUR_BLACK, 128);
    frame_buffer.draw_line(x, y + BLOCK_SIZE - 1, x + BLOCK_SIZE - 1, y + BLOCK_SIZE - 1,
                           COLOUR_BLACK, 128);
  }
}

static void piece_extent(s_piece piece, int& width, int& height, int& min_x, int& min_y)
{

  int max_x = 0, max_y = 0;
  min_x = 3;
  min_y = 3;

  for (int yy = 0; yy < 4; yy++) {
    for (int xx = 0; xx < 4; xx++) {
      if (piece.shape[piece.rotation][yy][xx]) {
        min_x = std::min(xx, min_x);
        min_y = std::min(yy, min_y);
        max_x = std::max(xx, max_x);
        max_y = std::max(yy, max_y);
      }
    }
  }
  width = (max_x - min_x) + 1;
  height = (max_y - min_y) + 1;
}

static void outline(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
  frame_buffer.draw_line(x - 1, y - 1, x + w, y - 1, COLOUR_BLACK, 128); // top
  frame_buffer.draw_line(x - 1, y - 1, x - 1, y + h, COLOUR_BLACK, 128); // left
  frame_buffer.draw_line(x + w, y - 1, x + w, y + h, COLOUR_WHITE, 128); // right
  frame_buffer.draw_line(x - 1, y + h, x + w, y + h, COLOUR_WHITE, 128); // bottom
}

void c_tetris::draw_next()
{

  int height, width, min_x, min_y;
  piece_extent(next_piece, width, height, min_x, min_y);
  width *= BLOCK_SIZE;
  height *= BLOCK_SIZE;

  {
    char message[20];
    snprintf(message, 20, "Next");
    int width = strlen(message) * 6;
    int x = 160 + ((160 - width) / 2);
    int y = 20;
    frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);
  }

  int window_width = 50;
  int window_height = 50;

  int window_x = 160 + (160 - window_width) / 2;
  int window_y = 35;

  int piece_x = window_x + ((window_width - width) / 2);
  int piece_y = window_y + ((window_height - height) / 2);

  frame_buffer.fill_rect(window_x, window_y, window_width, window_height, COLOUR_BLACK);
  outline(window_x, window_y, window_width, window_height);

  for (int yy = min_y; yy < 4; yy++) {
    for (int xx = min_x; xx < 4; xx++) {
      int px = (xx - min_x) * BLOCK_SIZE;
      int py = (yy - min_y) * BLOCK_SIZE;
      if (next_piece.shape[next_piece.rotation][yy][xx]) {
        draw_block(px + piece_x, py + piece_y, next_piece.colour);
      }
    }
  }
}

void c_tetris::draw_board()
{
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    for (int x = 0; x < BOARD_WIDTH; x++) {
      draw_block(x * BLOCK_SIZE + X_OFFSET, y * BLOCK_SIZE + Y_OFFSET, m_board[y][x]);
    }
  }

  outline(X_OFFSET, Y_OFFSET, BLOCK_SIZE * BOARD_WIDTH, BLOCK_SIZE * BOARD_HEIGHT);
}

void c_tetris::draw_piece(s_piece& p)
{
  for (int yy = 0; yy < 4; yy++)
    for (int xx = 0; xx < 4; xx++)
      if (p.shape[p.rotation][yy][xx]) {
        int px = (p.x + xx) * BLOCK_SIZE;
        int py = (p.y + yy) * BLOCK_SIZE;
        draw_block(px + X_OFFSET, py + Y_OFFSET, p.colour);
      }
}

bool c_tetris::check_collision(s_piece& p)
{
  for (int yy = 0; yy < 4; yy++) {
    for (int xx = 0; xx < 4; xx++) {
      if (p.shape[p.rotation][yy][xx]) {
        int bx = p.x + xx;
        int by = p.y + yy;

        if (bx < 0 || bx >= BOARD_WIDTH)
          return true;
        if (by >= BOARD_HEIGHT)
          return true;
        if (by >= 0 && m_board[by][bx])
          return true;
      }
    }
  }
  return false;
}

bool c_tetris::lock_piece()
{
  for (int yy = 0; yy < 4; yy++)
    for (int xx = 0; xx < 4; xx++) {
      if (m_current_piece.shape[m_current_piece.rotation][yy][xx]) {
        m_board[m_current_piece.y + yy][m_current_piece.x + xx] = m_current_piece.colour;
        if (m_current_piece.y + yy == 0) {
          return true;
        }
      }
    }

  clear_lines();
  spawn_piece();
  return false;
}

void c_tetris::clear_lines()
{
  int num_cleared = 0;
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    bool full = true;
    for (int x = 0; x < BOARD_WIDTH; x++)
      if (m_board[y][x] == 0)
        full = false;

    if (full) {
      num_cleared++;
      for (int yy = y; yy > 0; yy--)
        memcpy(m_board[yy], m_board[yy - 1], BOARD_WIDTH);
      memset(m_board[0], 0, BOARD_WIDTH);
      m_lines++;
    }
  }
  switch (num_cleared) {
  case 1:
    m_score += 40;
    break;
  case 2:
    m_score += 100;
    break;
  case 3:
    m_score += 300;
    break;
  case 4:
    m_score += 1200;
    break;
  default:
    break;
  }
  m_level = m_lines / 10;
  m_fall_speed = fall_speeds[std::clamp(m_level, 0, 20)];
}

void c_tetris::spawn_piece()
{
  m_current_piece = next_piece;
  next_piece = m_pieces[rand() % 7];
  m_current_piece.x = 3;
  m_current_piece.y = 0;
  m_current_piece.rotation = 0;
}

void c_tetris::init_pieces()
{
  int O[4][4][4] = {{
                        {1, 1, 0, 0},
                        {1, 1, 0, 0},
                        {0, 0, 0, 0},
                        {0, 0, 0, 0},
                    },
                    {
                        {1, 1, 0, 0},
                        {1, 1, 0, 0},
                        {0, 0, 0, 0},
                        {0, 0, 0, 0},
                    },
                    {
                        {1, 1, 0, 0},
                        {1, 1, 0, 0},
                        {0, 0, 0, 0},
                        {0, 0, 0, 0},
                    },
                    {
                        {1, 1, 0, 0},
                        {1, 1, 0, 0},
                        {0, 0, 0, 0},
                        {0, 0, 0, 0},
                    }

  };

  int I[4][4][4] = {
      {
          {0, 1, 0, 0},
          {0, 1, 0, 0},
          {0, 1, 0, 0},
          {0, 1, 0, 0},
      },
      {
          {0, 0, 0, 0},
          {1, 1, 1, 1},
          {0, 0, 0, 0},
          {0, 0, 0, 0},
      },
      {
          {0, 1, 0, 0},
          {0, 1, 0, 0},
          {0, 1, 0, 0},
          {0, 1, 0, 0},
      },
      {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
  };

  int S[4][4][4] = {{{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                    {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
                    {{0, 0, 0, 0}, {0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}},
                    {{1, 0, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}};

  int Z[4][4][4] = {{{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                    {{0, 0, 1, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
                    {{0, 0, 0, 0}, {1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
                    {{0, 1, 0, 0}, {1, 1, 0, 0}, {1, 0, 0, 0}, {0, 0, 0, 0}}};

  int L[4][4][4] = {{{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                    {{0, 1, 1, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
                    {{0, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
                    {{0, 1, 0, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}}};

  int J[4][4][4] = {{{0, 0, 0, 0}, {1, 1, 1, 0}, {1, 0, 0, 0}, {0, 0, 0, 0}},
                    {{1, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
                    {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                    {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}}};

  int T[4][4][4] = {{{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                    {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
                    {{0, 0, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
                    {{0, 1, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}};

  memcpy(m_pieces[0].shape, O, sizeof(O));
  memcpy(m_pieces[1].shape, I, sizeof(I));
  memcpy(m_pieces[2].shape, S, sizeof(S));
  memcpy(m_pieces[3].shape, Z, sizeof(Z));
  memcpy(m_pieces[4].shape, L, sizeof(L));
  memcpy(m_pieces[5].shape, J, sizeof(J));
  memcpy(m_pieces[6].shape, T, sizeof(T));
  m_pieces[0].colour = 1;
  m_pieces[1].colour = 2;
  m_pieces[2].colour = 3;
  m_pieces[3].colour = 4;
  m_pieces[4].colour = 5;
  m_pieces[5].colour = 6;
  m_pieces[6].colour = 7;
  next_piece = m_pieces[rand() % 7];
  m_lines = 0;
  m_score = 0;
  m_level = 0;
  m_fall_speed = fall_speeds[0];
}

c_tetris::c_tetris()
{
}

void draw_lines(int lines)
{
  char message[20];

  snprintf(message, 20, "Lines");
  int width = strlen(message) * 6;
  int x = 160 + ((160 - width) / 2);
  int y = 130;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);

  snprintf(message, 20, "%u", lines);
  width = strlen(message) * 6;
  x = 160 + ((160 - width) / 2);
  y = 145;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);
}

static void draw_score(int score)
{
  char message[20];

  snprintf(message, 20, "Score");
  int width = strlen(message) * 6;
  int x = 160 + ((160 - width) / 2);
  int y = 90;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);

  snprintf(message, 20, "%u", score);
  width = strlen(message) * 6;
  x = 160 + ((160 - width) / 2);
  y = 105;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);
}

static void draw_level(int level)
{
  char message[20];

  snprintf(message, 20, "Level");
  int width = strlen(message) * 6;
  int x = 160 + ((160 - width) / 2);
  int y = 170;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);

  snprintf(message, 20, "%u", level);
  width = strlen(message) * 6;
  x = 160 + ((160 - width) / 2);
  y = 185;
  frame_buffer.draw_string(x, y, font_8x5, message, COLOUR_BLACK);
}

static void wait_touch_release()
{
  uint32_t last_touch = get_millis();
  while (1) {
    if (is_touched()) {
      last_touch = get_millis();
    } else {
      if (get_millis() - last_touch > 100) {
        printf("return\n");
        return;
      }
    }
  }
}

static void game_over()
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

void high_score_screen(s_tetris_settings& settings)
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

void c_tetris::play(const char player[], s_tetris_settings& settings)
{
  memset(m_board, 0, sizeof(m_board));
  init_pieces();
  spawn_piece();

  while (1) {
    update_input();

    if (get_millis() - m_last_fall > m_fall_speed) {
      s_piece test = m_current_piece;
      test.y++;
      if (!check_collision(test))
        m_current_piece.y++;
      else {
        if (lock_piece())
          break;
      }
      m_last_fall = get_millis();
    }

    frame_buffer.clear(COLOUR_GREY);
    draw_board();
    draw_piece(m_current_piece);
    draw_next();
    draw_lines(m_lines);
    draw_score(m_score);
    draw_level(m_level);
    write_image();
  }
  for (int idx = 0; idx < 10; idx++) {
    if (m_score > settings.scores[idx].score) {
      for (int cpy = idx; cpy < 9; cpy++) {
        settings.scores[cpy + 1] = settings.scores[cpy];
      }
      settings.scores[idx].score = m_score;
      strcpy(settings.scores[idx].player, player);
      break;
    }
  }
  game_over();
  high_score_screen(settings);
}
