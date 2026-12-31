#pragma once

#include <cstdint>

struct s_snake_score {
  char player[16];
  int score;
};

struct s_snake_settings {
  s_snake_score scores[10];
};

class c_snake
{
public:

    static constexpr int GRID_W = 20;
    static constexpr int GRID_H = 20;
    static constexpr int CELL_SIZE = 10;
    static constexpr int MAX_LENGTH = GRID_W * GRID_H;
    static constexpr int OFFSET_X = 20;
    static constexpr int OFFSET_Y = (240 - (GRID_H * CELL_SIZE))/2;

    enum e_direction
    {
        UP,
        RIGHT,
        DOWN,
        LEFT
    };

    struct s_position
    {
        int8_t x;
        int8_t y;
    };

    c_snake();

    void init();
    bool update(uint32_t elapsed_ms);
    void draw();

    bool is_game_over() const { return game_over; }
    int get_score() const { return score; }
    void play(const char player[], s_snake_settings &settings);

private:

    s_position snake[MAX_LENGTH];
    int length;

    s_position food;

    e_direction direction;
    e_direction next_direction;

    int score;
    int level;
    bool game_over;

    uint32_t move_timer;
    uint32_t move_interval;

    void move();
    void spawn_food();
    bool check_collision(s_position p);
    void eat_food();
    void draw_cell(int x, int y, uint16_t colour);
};
