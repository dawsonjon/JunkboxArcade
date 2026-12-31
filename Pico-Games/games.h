#pragma once
#include <cstdint>

#include "chess.h"
#include "invaderoids.h"
#include "mahjong.h"
#include "snake.h"
#include "terrorform.h"
#include "tetris.h"

struct s_game_settings
{
  char players[10][16];
  s_tetris_settings tetris_settings;
  s_snake_settings snake_settings;
  s_terror_settings terror_settings;
  s_invaderoids_settings invaderoids_settings;
};

char* get_player(s_game_settings& game_settings);
void play_games(s_game_settings& settings);
bool play_again();
