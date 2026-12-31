#pragma once

#include <cstdint>

class c_mahjong
{
public:

    static constexpr int MAX_TILES = 144;

    static constexpr int TILE_W = 20;
    static constexpr int TILE_H = 26;

    static constexpr int TILE_STEP_X = 22;
    static constexpr int TILE_STEP_Y = 28;

    static constexpr int BOARD_X = 8;
    static constexpr int BOARD_Y = 8;

    enum s_game_state
    {
        PLAYING,
        WON,
        NO_MOVES,
        QUIT,
        HINT
    };

    struct s_tile
    {
        int16_t i;
        int8_t x;
        int8_t y;
        int8_t layer;

        uint8_t face;

        bool removed;
        //bool selected;
    };

    c_mahjong();

    void init(uint32_t seed);
    void select_at(int x, int y);
    void move_cursor(int dx, int dy);
    void select_cursor();
    void draw();
    uint32_t play(uint32_t seed);
    s_game_state get_state() const;
    int get_remaining_tiles() const;

private:

    s_tile m_tiles[MAX_TILES];

    int m_num_tiles;
    int m_selected_tile;
    int m_cursor_x;
    int m_cursor_y;
    s_game_state m_state;
    uint32_t m_random_seed;
    void grid_to_pixel(int x, int y, int layer, int& px, int& py);
    void create_layout();
    void shuffle_tiles();
    bool is_free(int index) const;
    bool is_match(int a, int b) const;
    bool is_removed(int index) const;
    void remove_pair(int a, int b);
    bool has_tile(int x, int y);
    bool has_any_moves() const;
    void hint();
    void check_game_state();
    uint32_t random();
    void draw_background();
    void draw_tile_sides(const s_tile& tile);
    void draw_tile(const s_tile& tile, bool selected, bool free);
    void draw_cursor();
    void draw_HUD();
    void draw_game_over();
};
