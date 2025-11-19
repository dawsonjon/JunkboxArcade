//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: game.h
// description: invaderoids game
// License: MIT
//

#ifndef __GAME_H__
#define __GAME_H__

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#include "asteroid.h"
#include "bullet.h"
#include "button.h"
#include "enemy.h"
#include "frame_buffer.h"
#include "player.h"
#include "sounds.h"

#define PLAYER_WIDTH 20
#define PLAYER_HEIGHT 30
#define ENEMY_WIDTH 16
#define ENEMY_HEIGHT 12

struct s_star
{
  int x, y;
  int speed;      // for parallax
  uint16_t color; // current color
  int baseBright; // baseline brightness level
};

struct s_score
{
  char name[11]; // 10 chars + terminator
  uint32_t score;
  uint32_t level;
};

class c_game
{

protected:
  uint16_t m_width;
  uint16_t m_height;
  uint16_t* m_buffer;

private:
  friend class c_player;
  friend class c_bullet;
  friend class c_enemy;
  friend class c_asteroid;
  friend class c_guardian;
  friend class c_dive_bomber;

  uint8_t m_num_players = 10;
  c_frame_buffer m_frame_buffer;
  c_sound_generator sound_generator;

  c_player m_player;
  c_button m_fire_button;
  c_button m_pause_button;
  c_button m_right_button;
  c_button m_left_button;
  c_asteroid asteroid;
  c_guardian guardian;
  c_dive_bomber dive_bomber;

public:
  std::vector<s_score> m_scores;
  uint8_t m_player_idx;
  char m_players[10][11];

protected:
  std::vector<c_bullet> m_player_bullets;
  int m_player_lives = 3;
  std::vector<c_enemy> m_enemies;
  std::vector<c_bullet> m_enemy_bullets;
  int m_enemy_dir = 1;    // 1 = right, -1 = left
  int m_enemy_y = 10;     // pixels to drop when edge hit
  int m_enemy_speed = 10; // pixels per step (horizontal)
  int m_num_rows = 3;
  int m_current_row = 0; // which row moves this tick
  uint32_t m_last_enemy_move;
  uint32_t m_last_enemy_shot;
  uint32_t m_current_move_delay;
  uint32_t m_total_score;
  uint32_t m_level;
  uint32_t m_tranche;
  uint32_t m_asteroid_interval;
  uint32_t m_asteroid_speed;
  uint32_t m_dive_bomber_interval;
  uint32_t m_dive_bomber_speed;
  uint32_t m_enemy_rate_of_fire;
  std::vector<s_star> m_stars;
  int m_num_stars = 40;
  uint32_t m_frame_count = 0;
  int count_enemies_alive();
  uint16_t gray_color(int brightness);
  void init_stars();
  void update_stars();
  void draw_stars();
  void enemy_fire();
  void setup_game();
  void move_enemies();
  bool is_game_over();
  void splash_screen();
  void splash_screen2();
  void high_score_screen();
  void game_over_screen();
  void next_level(c_track& next_jingle);
  void update_status();
  void draw();
  void collision_detection(c_track& klled_jingle);
  void pause();
  void set_difficulty();
  void insert_high_score(const char name[], int score, int level);
  void choose_player();
  void text_entry(char string[], uint8_t n);
  uint8_t get_char0(c_button* buttons[]);
  uint8_t get_char1(c_button* buttons[], uint8_t sel1);
  uint8_t get_char2(c_button* buttons[], uint8_t sel0, uint8_t sel1);

  // virtual functions to define hardware pecific functionality
  virtual void update_display() = 0;
  virtual void save_scores() = 0;
  virtual void load_scores() = 0;

public:
  c_game(uint16_t* buffer, uint16_t width, uint16_t height, uint32_t cpu_freq);
  void run();
};

#endif
