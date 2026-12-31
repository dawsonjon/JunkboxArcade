#pragma once
#include <cstdint>

#include "chess.h"
#include "mahjong.h"
#include "tetris.h"
#include "snake.h"
#include "terrorform.h"
#include "invaderoids.h"


struct s_game_settings{
  char players[10][16];
  s_tetris_settings tetris_settings;
  s_snake_settings snake_settings;
  s_terror_settings terror_settings;
  s_invaderoids_settings invaderoids_settings;
};

char* get_player(s_game_settings &game_settings);
void play_games(s_game_settings &settings);
