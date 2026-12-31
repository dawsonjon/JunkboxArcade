//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2026
// filename: simple_ui.cpp
// description: A wrapper to select games

#include "games.h"
#include "simple_ui.h"

#include "button.h"
#include "colours.h"
#include "fonts.h"
#include "frame_buffer.h"
#include <cstdlib>
#include <cstring>

#include <cstdio>

// hardware specific functions to be provided by integrator
extern button button_left, button_right, button_up, button_down;
extern c_frame_buffer frame_buffer;
extern void write_image();
extern uint32_t get_millis();
extern bool is_touched();
extern void get_point(int16_t& x, int16_t& y);

static int select_game()
{
  const char* items[] = {"Micromax Chess", "Mahjong Solitaire", "Tetroids",     "Snake",
                         "TerrorForm",     "Invaderoids",       "Select Player"};
  c_menu menu("Select Game", items, 6);
  menu.set_enabled(true);
  while (1) {
    menu.update();
    if (menu.get_ok() || menu.get_cancel()) {
      menu.set_enabled(false);
      int selection = menu.get_selection();
      return selection;
    }
    menu.draw();
    write_image();
  }
}

static int select_player(s_game_settings& game_settings)
{

  const char* items[10];
  for (int i = 0; i < 10; i++) {
    items[i] = game_settings.players[i];
  }
  c_menu menu("Select Player", items, 10);
  menu.set_enabled(true);
  while (1) {
    menu.update();
    if (menu.get_ok() || menu.get_cancel()) {
      menu.set_enabled(false);
      int selection = menu.get_selection();
      return selection;
    }
    menu.draw();
    write_image();
  }
}

char* get_player(s_game_settings& game_settings)
{
  int player_idx = select_player(game_settings);
  c_keyboard keyboard("Edit Player");
  keyboard.set_string(game_settings.players[player_idx], 16);
  while (1) {
    keyboard.update();
    keyboard.draw();
    if (keyboard.is_ok()) {
      return game_settings.players[player_idx];
    }
    write_image();
  }
}

static bool play_again()
{
  c_yes_no_box yes_no_box("Play Again?");
  while (1) {
    yes_no_box.update();
    if (yes_no_box.yes_is_pressed())
      return true;
    if (yes_no_box.no_is_pressed())
      return false;
    yes_no_box.draw();
    write_image();
  }
}

c_tetris tetris;
c_snake snake;
c_mahjong mahjong;
c_terror_form terrorform;
c_game invaderoids(320, 240, 120e6);
static const char* player = NULL;
void play_games(s_game_settings& game_settings)
{

  if (player == NULL)
    player = game_settings.players[0];
  uint32_t seed = rand();
  int game = select_game();
  do {
    switch (game) {
    case 0:
    default:
      play_chess();
      break;

    case 1:
      seed = mahjong.play(seed);
      break;

    case 2:
      tetris.play(player, game_settings.tetris_settings);
      break;

    case 3:
      snake.play(player, game_settings.snake_settings);
      break;

    case 4:
      terrorform.play(player, game_settings.terror_settings);
      break;

    case 5:
      invaderoids.run(game_settings.invaderoids_settings);
      break;

    case 6:
      player = get_player(game_settings);
      return;
    };
  } while (play_again());
}
