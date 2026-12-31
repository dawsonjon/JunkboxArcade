#ifndef __TETRIS__H__
#define __TETRIS__H__

#include <cstdint>
#include <cstring>

const int BOARD_WIDTH = 10;
const int BOARD_HEIGHT = 20;
const int BLOCK_SIZE = 11;
const int X_OFFSET = 20;
const int Y_OFFSET = 10;

struct s_score
{
  char player[16];
  int score;
};

struct s_tetris_settings
{
  s_score scores[10];
};

struct s_piece
{
  int shape[4][4][4]; // 4×4 grid for rotations
  int x, y;           // position on the board
  int rotation;
  uint8_t colour;
};

const int fall_speeds[] = {
    887, // level 0
    820, // 1
    753, // 2
    686, // 3
    619, // 4
    552, // 5
    468, // 6
    368, // 7
    284, // 8
    184, // 9
    167, // 10
    150, // 11
    133, // 12
    117, // 13
    100, // 14
    100, // 15
    83,  // 16
    83,  // 17
    67,  // 18
    67,  // 19
    50   // 20
};

class c_tetris
{

  // Tetris board (0 = empty, >0 = block color/index)
  uint8_t m_board[BOARD_HEIGHT][BOARD_WIDTH];

  // Placeholder piece list
  s_piece m_pieces[7]; // O, I, S, Z, L, J, T
  s_piece m_current_piece;
  s_piece next_piece;

  unsigned long m_last_fall = 0;
  unsigned int m_fall_speed = fall_speeds[0];
  int m_lines = 0;
  int m_score = 0;
  int m_level = 0;

  void update_input();
  void draw_board();
  void draw_piece(s_piece& p);
  void draw_next();
  bool check_collision(s_piece& p);
  bool lock_piece();
  void clear_lines();
  void spawn_piece();
  void init_pieces();

public:
  c_tetris();
  void play(const char player[], s_tetris_settings& settings);
};

#endif
