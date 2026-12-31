//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2026
// filename: chess.cpp
// description: A Pi Pico wrapper for the excellent micro-max chess by H. G. Muller
// License: MIT
//

#include "button.h"
#include "colours.h"
#include "fonts.h"
#include "frame_buffer.h"
#include "simple_ui.h"
#include <cstdlib>
#include <cstring>

#include "src/chess/bishop.h"
#include "src/chess/board_black.h"
#include "src/chess/board_white.h"
#include "src/chess/king.h"
#include "src/chess/knight.h"
#include "src/chess/micromax_chess.h"
#include "src/chess/pawn.h"
#include "src/chess/queen.h"
#include "src/chess/rook.h"

// hardware specific functions to be provided by integrator
extern button button_left, button_right, button_up, button_down;
extern c_frame_buffer frame_buffer;
extern void write_image();
extern uint32_t get_millis();
extern bool is_touched();
extern void get_point(int16_t& x, int16_t& y);

bool quit = false;
static void draw_piece(uint16_t x, uint16_t y, uint8_t piece, uint8_t colour, bool black_square)
{

  uint8_t const* image;
  uint16_t const* palette;
  switch (piece) {
  case '+':
  case '*':
    image = (uint8_t*)pawn;
    palette = pawn_palette;
    break;
  case 'r':
  case 'R':
    image = (uint8_t*)rook;
    palette = rook_palette;
    break;
  case 'n':
  case 'N':
    image = (uint8_t*)knight;
    palette = knight_palette;
    break;
  case 'b':
  case 'B':
    image = (uint8_t*)bishop;
    palette = bishop_palette;
    break;
  case 'q':
  case 'Q':
    image = (uint8_t*)queen;
    palette = queen_palette;
    break;
  case 'k':
  case 'K':
    image = (uint8_t*)king;
    palette = king_palette;
    break;

  default:
    uint16_t w = 30, h = 30;
    for (uint16_t yy = 0; yy < h; yy++) {
      for (uint16_t xx = 0; xx < w; xx++) {
        uint16_t white_pixel = board_white_palette[board_white[yy][xx]];
        uint16_t black_pixel = board_black_palette[board_black[yy][xx]];
        frame_buffer.set_pixel(x + xx, y + yy, black_square ? black_pixel : white_pixel);
      }
    }
    return;
  }

  uint16_t w = 30, h = 30;
  for (uint16_t yy = 0; yy < h; yy++) {
    for (uint16_t xx = 0; xx < w; xx++) {
      uint16_t pixel = palette[image[yy * w + xx]];
      uint16_t white_pixel = board_white_palette[board_white[yy][xx]];
      uint16_t black_pixel = board_black_palette[board_black[yy][xx]];
      if (pixel == 0xffff) {
        frame_buffer.set_pixel(x + xx, y + yy, black_square ? black_pixel : white_pixel);
      } else {
        frame_buffer.set_pixel(x + xx, y + yy, colour ? ~pixel : pixel);
      }
    }
  }
}

static void draw_message(const char message[], int offset = 0)
{
  int width = strlen(message) * 6;
  int height = 16;
  int x = 240 + (80 - width) / 2;
  int y = (240 - height) / 2;
  frame_buffer.draw_string(x, y + offset * 10, font_8x5, message, COLOUR_WHITE);
}

static void draw_board()
{
  for (int file = 0; file < 8; file++) {
    for (int rank = 0; rank < 8; rank++) {
      int index = rank << 4 | file;
      int piece_colour = board[index] & 8;
      bool is_black = (file & 1) ^ (rank & 1);
      draw_piece(file * 30, rank * 30, n[board[index] & 15], piece_colour, is_black);
    }
  }
}

static void outline(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
  frame_buffer.draw_line(x - 1, y - 1, x + w, y - 1, COLOUR_BLACK, 128); // top
  frame_buffer.draw_line(x - 1, y - 1, x - 1, y + h, COLOUR_BLACK, 128); // left
  frame_buffer.draw_line(x + w, y - 1, x + w, y + h, COLOUR_WHITE, 128); // right
  frame_buffer.draw_line(x - 1, y + h, x + w, y + h, COLOUR_WHITE, 128); // bottom
}
c_key quit_button(250, 30, 60, 30, "QUIT");

static void draw()
{
  frame_buffer.clear(COLOUR_GREY);
  draw_board();
  frame_buffer.fill_rect(245, 80, 70, 80, COLOUR_BLACK);
  outline(245, 80, 70, 80);
  quit_button.draw();
}

int cursor_x;
int cursor_y;
int selection_x;
int selection_y;
int from_x = -1;
int from_y = -1;

bool check_buttons()
{

  bool selected = false;
  if (button_right.is_pressed()) {
    cursor_x = (cursor_x + 1);
    if (cursor_x > 8)
      cursor_x = 0;
  }
  if (button_down.is_pressed()) {
    cursor_y = (cursor_y + 1);
    if (cursor_y > 7)
      cursor_y = 0;
  }
  if (button_left.is_pressed()) {
    cursor_x = (cursor_x - 1);
    if (cursor_x < 0)
      cursor_x = 8;
  }
  if (button_up.is_pressed()) {
    cursor_y = (cursor_y - 1);
    if (cursor_y < 0)
      cursor_y = 7;
  }

  if (cursor_x < 8) {
    frame_buffer.draw_rect(cursor_x * 30, cursor_y * 30, 30, 30, COLOUR_PURPLE);
  } else {
    frame_buffer.draw_rect(250, 30, 60, 30, COLOUR_PURPLE);
  }

  static bool right_held = false, left_held = false, up_held = false, down_held = false;
  selection_x = cursor_x;
  selection_y = cursor_y;
  if (button_right.is_held()) {
    if (!right_held) {
      if (cursor_x > 7)
        quit = true;
      selected = true;
    }
    right_held = true;
  } else
    right_held = false;

  if (button_down.is_held()) {
    if (!down_held) {
      if (cursor_x > 7)
        quit = true;
      selected = true;
    }
    down_held = true;
  } else
    down_held = false;

  if (button_left.is_held()) {
    if (!left_held) {
      if (cursor_x > 7)
        quit = true;
      selected = true;
    }
    left_held = true;
  } else
    left_held = false;

  if (button_up.is_held()) {
    if (!up_held) {
      if (cursor_x > 7)
        quit = true;
      selected = true;
    }
    up_held = true;
  } else
    up_held = false;

  return selected;
}

bool check_touch()
{

  bool selection = false;
  static bool held = false;
  if (is_touched()) {
    if (!held) {
      int16_t x, y;
      get_point(x, y);
      selection_x = x / 30;
      selection_y = y / 30;
      selection = true;
    }
    held = true;
  } else
    held = false;
  return selection;
}

void get_selection(int& pos)
{
  while (1) {
    draw();
    draw_message("White Moves", -1);
    draw_message("Enter Move", 1);
    if (check_buttons())
      break;
    if (check_touch())
      break;
    if (from_x >= 0) {
      frame_buffer.draw_rect(from_x * 30, from_y * 30, 30, 30, COLOUR_CYAN);
    }
    write_image();
    quit_button.update();
    if (quit_button.is_pressed()) {
      quit = true;
      return;
    }
  }
  pos = selection_y << 4 | selection_x;
}

static void get_next_move(int& from_pos, int& to_pos)
{
  get_selection(from_pos);
  if (quit)
    return;
  from_x = selection_x;
  from_y = selection_y;
  get_selection(to_pos);
  if (quit)
    return;
  from_x = -1;
}

static void game_over()
{

  frame_buffer.fill_rect(0, 0, 320, 240, COLOUR_BLACK, 128);
  const char message[] = "Game Over";
  int width = strlen(message) * 12;
  int height = 16;
  int x = (320 - width) / 2;
  int y = (240 - height) / 2;
  frame_buffer.draw_string(x, y, font_16x12, message, COLOUR_WHITE);
  {
    const char message[] = "Checkmate Black Wins!!!";
    width = strlen(message) * 12;
    height = 16;
    x = (320 - width) / 2;
    y = (240 - height) / 2;
    frame_buffer.draw_string(x, y + 20, font_16x12, message, COLOUR_WHITE);
  }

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
    if (is_touched())
      return;
  }

  uint32_t last_touch = get_millis();
  while (1) {
    if (is_touched())
      last_touch = get_millis();
    else if (get_millis() - last_touch > 100)
      break;
  }
}

void play_chess()
{

  int j, k = 8;
  char c[5];

  for (int i = 0; i < 8; i++) {
    board[i] = (board[i + V] = o[i + 24] + 40) + 8;
    board[i + 16] = 18;
    board[i + 96] = 9; /* initial board setup*/
    for (int j = 0; j < 8; j++)
      board[16 * j + i + 8] = (i - 4) * (i - 4) + (j - 3.5) * (j - 3.5); /* center-pts table   */
  } /*(in unused half b[])*/
  for (int i = M; i < 1035; i++)
    T[i] = rand() >> 9;

  while (1) {

    N = 0;
    if (k & 8) {
      int from_pos, to_pos;
      draw();
      write_image();
      get_next_move(from_pos, to_pos);
      K = from_pos;
      L = to_pos;
    } else {
      draw();
      draw_message("Black Moves", -1);
      draw_message("Thinking...", 1);
      write_image();
      D(k, -I, I, Q, O, 8, 0);
      draw();
      draw_message("Done", 1);
      write_image();
    }

    int result = D(k, -I, I, Q, O, 9, 2);

    if (result == I) {
      k ^= 24;                               /* check legality & do*/
      const int s = D(k, -I, I, Q, O, 0, 3); /* probe next side    */
      printf("Status: score=%d, K=%d, L=%d\n", s, K, L);
      if (s < -I / 2 + 100) {
        printf("Checkmate! %s wins.\n", k - 8 ? "White" : "Black");
        break;
      }
      if (!s && !K) {
        printf("Stalemate!\n");
        break;
      }
    }
    if (quit)
      return;
  }

  uint32_t last_touch = get_millis();
  while (1) {
    if (is_touched())
      last_touch = get_millis();
    else if (get_millis() - last_touch > 100)
      break;
  }
  game_over();
}
