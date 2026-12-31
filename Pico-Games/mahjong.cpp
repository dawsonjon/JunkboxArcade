//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2026
// filename: mahjong.cpp
// description: A simpe implementation of Mahjong for the Pi Pico
// License: MIT
//



#include "mahjong.h"
#include <cstring>
#include <cstdio>
#include "fonts.h"
#include "button.h"
#include "colours.h"
#include "frame_buffer.h"
#include "simple_ui.h"
#include "src/mahjong/tile_image.h"
#include "src/mahjong/tile_00.h"
#include "src/mahjong/tile_01.h"
#include "src/mahjong/tile_02.h"
#include "src/mahjong/tile_03.h"
#include "src/mahjong/tile_04.h"
#include "src/mahjong/tile_05.h"
#include "src/mahjong/tile_06.h"
#include "src/mahjong/tile_07.h"
#include "src/mahjong/tile_08.h"
#include "src/mahjong/tile_09.h"
#include "src/mahjong/tile_10.h"
#include "src/mahjong/tile_11.h"
#include "src/mahjong/tile_12.h"
#include "src/mahjong/tile_13.h"
#include "src/mahjong/tile_14.h"
#include "src/mahjong/tile_15.h"
#include "src/mahjong/tile_16.h"
#include "src/mahjong/tile_17.h"
#include "src/mahjong/tile_18.h"
#include "src/mahjong/tile_19.h"
#include "src/mahjong/tile_20.h"
#include "src/mahjong/tile_21.h"
#include "src/mahjong/tile_22.h"
#include "src/mahjong/tile_23.h"
#include "src/mahjong/tile_24.h"
#include "src/mahjong/tile_25.h"
#include "src/mahjong/tile_26.h"
#include "src/mahjong/tile_27.h"
#include "src/mahjong/tile_28.h"
#include "src/mahjong/tile_29.h"
#include "src/mahjong/tile_30.h"
#include "src/mahjong/tile_31.h"
#include "src/mahjong/tile_32.h"
#include "src/mahjong/tile_33.h"
#include "src/mahjong/tile_34.h"
#include "src/mahjong/tile_35.h"

const uint8_t *tile_images[] = {
  tile_00[0],
  tile_01[0],
  tile_02[0],
  tile_03[0],
  tile_04[0],
  tile_05[0],
  tile_06[0],
  tile_07[0],
  tile_08[0],
  tile_09[0],
  tile_10[0],
  tile_11[0],
  tile_12[0],
  tile_13[0],
  tile_14[0],
  tile_15[0],
  tile_16[0],
  tile_17[0],
  tile_18[0],
  tile_19[0],
  tile_20[0],
  tile_21[0],
  tile_22[0],
  tile_23[0],
  tile_24[0],
  tile_25[0],
  tile_26[0],
  tile_27[0],
  tile_28[0],
  tile_29[0],
  tile_30[0],
  tile_31[0],
  tile_32[0],
  tile_33[0],
  tile_34[0],
  tile_35[0],
};

const uint16_t *tile_palettes[] = {
  tile_00_palette,
  tile_01_palette,
  tile_02_palette,
  tile_03_palette,
  tile_04_palette,
  tile_05_palette,
  tile_06_palette,
  tile_07_palette,
  tile_08_palette,
  tile_09_palette,
  tile_10_palette,
  tile_11_palette,
  tile_12_palette,
  tile_13_palette,
  tile_14_palette,
  tile_15_palette,
  tile_16_palette,
  tile_17_palette,
  tile_18_palette,
  tile_19_palette,
  tile_20_palette,
  tile_21_palette,
  tile_22_palette,
  tile_23_palette,
  tile_24_palette,
  tile_25_palette,
  tile_26_palette,
  tile_27_palette,
  tile_28_palette,
  tile_29_palette,
  tile_30_palette,
  tile_31_palette,
  tile_32_palette,
  tile_33_palette,
  tile_34_palette,
  tile_35_palette,
};

const int num_tile_faces = 36;


extern button button_left, button_right, button_up, button_down;
extern c_frame_buffer frame_buffer;
extern void write_image();
extern uint32_t get_millis();
bool is_touched();
void get_point(int16_t &x, int16_t &y);

c_mahjong::c_mahjong()
{
}

void c_mahjong::init(uint32_t seed)
{
    m_random_seed = seed;

    m_num_tiles = 0;
    m_selected_tile = -1;

    m_cursor_x = 0;
    m_cursor_y = 0;

    m_state = PLAYING;

    create_layout();
    shuffle_tiles();
}

void c_mahjong::grid_to_pixel(int x, int y, int layer, int& px, int& py){
    px = BOARD_X + x * TILE_STEP_X + layer * 3;
    py = BOARD_Y + y * TILE_STEP_Y - layer * 3;
}

void c_mahjong::create_layout()
{
    m_num_tiles = 0;

    // -----------------------------------------
    // Layer 0: Base layer (87 tiles)
    // -----------------------------------------

    const uint8_t row_widths[8] =
    {
        12, 8, 10, 14, 13, 10, 8, 12
    };

    for (int y = 0; y < 8; y++)
    {
        int width = row_widths[y];
        int start = (14 - width) / 2;

        for (int x = start; x < start + width; x++)
        {
            s_tile& t = m_tiles[m_num_tiles++];

            t.x = x;
            t.y = y;
            t.layer = 0;
            t.face = 0;
            t.removed = false;
            //t.selected = false;
            t.i = m_num_tiles-1;
        }
    }

    // -----------------------------------------
    // Layer 1: 6 x 6 (36 tiles)
    // -----------------------------------------

    for (int y = 1; y < 7; y++)
    {
        for (int x = 3; x < 9; x++)
        {
            s_tile& t = m_tiles[m_num_tiles++];

            t.x = x;
            t.y = y;
            t.layer = 1;
            t.face = 0;
            t.removed = false;
            //t.selected = false;
            t.i = m_num_tiles-1;
        }
    }

    // -----------------------------------------
    // Layer 2: 4 x 4 (16 tiles)
    // -----------------------------------------

    for (int y = 2; y < 6; y++)
    {
        for (int x = 4; x < 8; x++)
        {
            s_tile& t = m_tiles[m_num_tiles++];

            t.x = x;
            t.y = y;
            t.layer = 2;
            t.face = 0;
            t.removed = false;
            //t.selected = false;
            t.i = m_num_tiles-1;
        }
    }

    // -----------------------------------------
    // Layer 3: 2 x 2 (4 tiles)
    // -----------------------------------------

    for (int y = 3; y < 5; y++)
    {
        for (int x = 5; x < 7; x++)
        {
            s_tile& t = m_tiles[m_num_tiles++];

            t.x = x;
            t.y = y;
            t.layer = 3;
            t.face = 0;
            t.removed = false;
            //t.selected = false;
            t.i = m_num_tiles-1;
        }
    }

    // -----------------------------------------
    // Layer 4: Top tile (1 tile)
    // -----------------------------------------

    s_tile& t = m_tiles[m_num_tiles++];

    t.x = 5;
    t.y = 3;
    t.layer = 4;
    t.face = 0;
    t.removed = false;
    //t.selected = false;
    t.i = m_num_tiles-1;
}

uint32_t c_mahjong::random()
{
    m_random_seed ^= m_random_seed << 13;
    m_random_seed ^= m_random_seed >> 17;
    m_random_seed ^= m_random_seed << 5;

    return m_random_seed;
}

void c_mahjong::shuffle_tiles()
{
    uint8_t faces[MAX_TILES];

    // Generate matching pairs
    for (int i = 0; i < m_num_tiles / 4; i++)
    {
        faces[i * 4]     = i;
        faces[i * 4 + 1] = i;
        faces[i * 4 + 2] = i;
        faces[i * 4 + 3] = i;
    }

    // Shuffle
    for (int i = m_num_tiles - 1; i > 0; i--)
    {
        int j = random() % (i + 1);

        uint8_t temp = faces[i];
        faces[i] = faces[j];
        faces[j] = temp;
    }

    // Assign faces to tiles
    for (int i = 0; i < m_num_tiles; i++)
    {
        m_tiles[i].face = faces[i];
    }
}

bool c_mahjong::is_free(int index) const
{
    const s_tile& t = m_tiles[index];

    if (t.removed)
        return false;

    bool left_blocked = false;
    bool right_blocked = false;
    bool above_blocked = false;

    for (int i = 0; i < m_num_tiles; i++)
    {
        if (i == index || m_tiles[i].removed)
            continue;

        const s_tile& other = m_tiles[i];

        // Tile above
        if (other.x == t.x &&
            other.y == t.y &&
            other.layer > t.layer)
        {
            above_blocked = true;
        }

        // Same layer, left neighbour
        if (other.layer == t.layer &&
            other.y == t.y &&
            other.x == t.x - 1)
        {
            left_blocked = true;
        }

        // Same layer, right neighbour
        if (other.layer == t.layer &&
            other.y == t.y &&
            other.x == t.x + 1)
        {
            right_blocked = true;
        }
    }

    return !above_blocked &&
           (!left_blocked || !right_blocked);
}

bool c_mahjong::is_match(int a, int b) const
{
    if (a < 0 || b < 0)
        return false;

    if (a == b)
        return false;

    if (!is_free(a) || !is_free(b))
        return false;

    return m_tiles[a].face == m_tiles[b].face;
}

void c_mahjong::remove_pair(int a, int b)
{
    m_tiles[a].removed = true;
    m_tiles[b].removed = true;

    //m_tiles[a].selected = false;
    //m_tiles[b].selected = false;

    m_selected_tile = -1;

    check_game_state();
}

void c_mahjong::select_at(int x, int y)
{
    if (m_state != PLAYING)
        return;

    int selected = -1;

    // Search backwards so upper tiles are found first
    for (int i = m_num_tiles - 1; i >= 0; i--)
    {
        const s_tile& t = m_tiles[i];

        if (t.removed)
            continue;

        int px, py;
        grid_to_pixel(t.x, t.y, t.layer, px, py);

        if (x >= px && x < px + TILE_W &&
            y >= py && y < py + TILE_H)
        {
            if (is_free(i))
                selected = i;

            break;
        }
    }

    if (selected < 0)
        return;

    // First selection
    if (m_selected_tile < 0)
    {
        m_selected_tile = selected;
        return;
    }

    // Clicking the same tile deselects it
    if (selected == m_selected_tile)
    {
        m_selected_tile = -1;
        return;
    }

    // Check for matching pair
    if (is_match(m_selected_tile, selected))
    {
        remove_pair(m_selected_tile, selected);
    }
    else
    {
        m_selected_tile = selected;
    }

}

bool c_mahjong::has_any_moves() const
{
    for (int i = 0; i < m_num_tiles; i++)
    {
        if (!is_free(i))
            continue;

        for (int j = i + 1; j < m_num_tiles; j++)
        {
            if (!is_free(j))
                continue;

            if (m_tiles[i].face == m_tiles[j].face)
                return true;
        }
    }

    return false;
}

void c_mahjong::hint()
{
    for (int i = 0; i < m_num_tiles; i++)
    {
        if (!is_free(i))
            continue;

        for (int j = i + 1; j < m_num_tiles; j++)
        {
            if (!is_free(j))
                continue;

            if (m_tiles[i].face == m_tiles[j].face)
            {
                int x, y;
                grid_to_pixel(m_tiles[i].x, m_tiles[i].y, m_tiles[i].layer, x, y);
                frame_buffer.fill_rect(x, y, TILE_W, TILE_H, COLOUR_RED, 128);
                grid_to_pixel(m_tiles[j].x, m_tiles[j].y, m_tiles[j].layer, x, y);
                frame_buffer.fill_rect(x, y, TILE_W, TILE_H, COLOUR_RED, 128);
                write_image();
                uint32_t start_time = get_millis();
                while(get_millis()-start_time < 1000){}
                m_state = PLAYING; 
                return;
            }
        }
    }


}

void c_mahjong::check_game_state()
{
    int remaining = 0;

    for (int i = 0; i < m_num_tiles; i++)
    {
        if (!m_tiles[i].removed)
            remaining++;
    }

    if (remaining == 0)
    {
        m_state = WON;
    }
    else if (!has_any_moves())
    {
        m_state = NO_MOVES;
    }
}

void c_mahjong::move_cursor(int dx, int dy)
{
    m_cursor_x += dx;
    m_cursor_y += dy;

    if (m_cursor_x < 0) m_cursor_x = 13;
    if (m_cursor_x > 13) m_cursor_x = 0;

    if (m_cursor_y < 0) m_cursor_y = 7;
    if (m_cursor_y > 7) m_cursor_y = 0;
}

void c_mahjong::select_cursor()
{
    if(m_cursor_x == 0 && m_cursor_y == 1) {
        m_state = QUIT;
        return;
    }
    if(m_cursor_x == 13 && m_cursor_y == 1) {
        m_state = HINT;
        return;
    }

    int px, py;
    grid_to_pixel(m_cursor_x, m_cursor_y, 0, px, py);
    px+=13;
    py+=13;
    select_at(px, py);
}

void c_mahjong::draw_background()
{
    frame_buffer.clear(COLOUR_GREEN);
}

void draw_tile_image(int px, int py, int face) {
    for(int yy=0; yy<26; yy++){
      for(int xx=0; xx<20; xx++){
        uint16_t pixel = tile_palettes[face][ tile_images[face][yy*20+xx] ];
        if(pixel)
          frame_buffer.set_pixel(xx+px, yy+py, pixel);
      }
    }
}

void c_mahjong::draw_tile_sides(const s_tile& tile){

    int px, py;
    grid_to_pixel(tile.x, tile.y, tile.layer, px, py);

    for(int yy=0; yy<TILE_IMAGE_HEIGHT; yy++){
      for(int xx=0; xx<TILE_IMAGE_WIDTH; xx++){
        uint16_t pixel = tile_image_palette[tile_image[yy][xx]];
        if(pixel)
          frame_buffer.set_pixel(xx+px-3, yy+py, pixel);
      }
    }
}

void c_mahjong::draw_tile(const s_tile& tile,
                       bool selected,
                       bool free)
{
    int px, py;
    grid_to_pixel(tile.x, tile.y, tile.layer, px, py);

    if(tile.face < num_tile_faces) {
      draw_tile_image(px, py, tile.face);
    }

    //highlight selected tiles
    if(selected){
      frame_buffer.draw_rect(px, py, TILE_W, TILE_H, COLOUR_CYAN);
      frame_buffer.fill_rect(px, py, TILE_W, TILE_H, COLOUR_WHITE, 64);
    }
    //dim blocked tiles
    if(!free)
      frame_buffer.fill_rect(px, py, TILE_W, TILE_H, COLOUR_BLACK, 64);

}

bool c_mahjong::has_tile(int x, int y){
    for (int i = 0; i < m_num_tiles; i++)
    {
        s_tile &t = m_tiles[i];

        if (t.removed)
            continue;

        if(t.x == x && t.y == y) return true;

    }

    return false;
}

void c_mahjong::draw_cursor()
{
    s_tile topmost;
    topmost.layer = 0;
    topmost.x = m_cursor_x;
    topmost.y = m_cursor_y;
    bool tile_found = false;

    for (int i = 0; i < m_num_tiles; i++)
    {
        s_tile &t = m_tiles[i];

        if (t.removed)
            continue;

        if(t.layer >= topmost.layer && t.x == m_cursor_x && t.y == m_cursor_y){
          topmost = t;
          tile_found = true;
        }
    }

    if(tile_found){
      if(m_selected_tile != topmost.i){
        int px = BOARD_X + topmost.x * TILE_STEP_X
                          + topmost.layer * 3;

        int py = BOARD_Y + topmost.y * TILE_STEP_Y
                          - topmost.layer * 3;
        frame_buffer.draw_rect(px, py, TILE_W, TILE_H, COLOUR_MAGENTA);
      }
    } else {
        int px = BOARD_X + m_cursor_x * TILE_STEP_X;
        int py = BOARD_Y + m_cursor_y * TILE_STEP_Y;
        frame_buffer.fill_rect(px-3, py+3, TILE_W, TILE_H, COLOUR_BLACK, 64);
    }

}

void c_mahjong::draw_HUD()
{
    // TODO:
    // Display remaining tiles
    // Display elapsed time
    // Display number of pairs removed
}

void c_mahjong::draw_game_over()
{

  frame_buffer.fill_rect(0, 0, 320, 240, COLOUR_BLACK, 128);
  const char message[] = "Game Over";
  int width = strlen(message)*12;
  int height = 16;
  int x = (320-width)/2;
  int y = (240-height)/2;
  frame_buffer.draw_string(x, y, font_16x12, message, COLOUR_WHITE);
  if(m_state == WON){
    const char message[] = "Game Won!!!";
    width = strlen(message)*12;
    height = 16;
    x = (320-width)/2;
    y = (240-height)/2;
    frame_buffer.draw_string(x, y+20, font_16x12, message, COLOUR_WHITE);
  } else {
    const char message[] = "No More Moves!!!";
    width = strlen(message)*12;
    height = 16;
    x = (320-width)/2;
    y = (240-height)/2;
    frame_buffer.draw_string(x, y+20, font_16x12, message, COLOUR_WHITE);
  }

  write_image();
  while(1){
    if(button_up.is_pressed()) return;
    if(button_down.is_pressed()) return;
    if(button_left.is_pressed()) return;
    if(button_right.is_pressed()) return;
    if(is_touched()) return;
  }

}

void c_mahjong::draw()
{
    draw_background();
    
    //quit button
    int quit_x, quit_y;
    grid_to_pixel(0, 1, 0, quit_x, quit_y);
    frame_buffer.fill_rect(quit_x, quit_y, TILE_W, TILE_H, COLOUR_RED);
    frame_buffer.draw_char(quit_x+2, quit_y+2, font_16x12, 'X', COLOUR_WHITE);

    //hint button
    int hint_x, hint_y;
    grid_to_pixel(13, 1, 0, hint_x, hint_y);
    frame_buffer.fill_rect(hint_x, hint_y, TILE_W, TILE_H, COLOUR_BLUE);
    frame_buffer.draw_char(hint_x+2, hint_y+2, font_16x12, '?', COLOUR_WHITE);

    // Draw tiles in layer order
    for (int layer = 0; layer < 5; layer++)
    {
        for (int x = 13; x>=0; x--){
          for (int y = 0; y<8; y++){
            for (int i = 0; i < m_num_tiles; i++)
            {
                s_tile& t = m_tiles[i];

                if (t.removed || t.layer != layer || t.x != x || t.y != y)
                    continue;

                draw_tile_sides(t);
            }
          }
        }

        for (int i = 0; i < m_num_tiles; i++)
        {
            s_tile& t = m_tiles[i];

            if (t.removed || t.layer != layer)
                continue;

            draw_tile(t, i == m_selected_tile, is_free(i));
        }
    }

    draw_cursor();
    draw_HUD();

}

c_mahjong::s_game_state c_mahjong::get_state() const
{
    return m_state;
}

int c_mahjong::get_remaining_tiles() const
{
    int count = 0;

    for (int i = 0; i < m_num_tiles; i++)
    {
        if (!m_tiles[i].removed)
            count++;
    }

    return count;
}

uint32_t c_mahjong::play(uint32_t seed)
{
    init(seed);

    while(1){

       static bool held = false;
       if(is_touched()){
         int16_t x, y;
         get_point(x, y);
         m_cursor_x = (x-BOARD_X)/TILE_STEP_X;
         m_cursor_y = (y-BOARD_Y)/TILE_STEP_Y;
         if(!held){
            if(m_cursor_x == 0 && m_cursor_y == 1) {
                m_state = QUIT;
            } else if(m_cursor_x == 13 && m_cursor_y == 1) {
                m_state = HINT;
            } else {
                select_at(x, y);
            }
         } 
         held = true;
       } else held = false;

      if(button_right.is_pressed()) move_cursor( 1, 0);
      if(button_down.is_pressed()) move_cursor( 0, 1);
      if(button_left.is_pressed()) move_cursor( -1, 0);
      if(button_up.is_pressed()) move_cursor( 0, -1);

      static bool right_held = false, left_held = false, up_held = false, down_held = false;

      if(button_right.is_held()){
        if(!right_held) select_cursor();
        right_held = true;
      } else right_held = false;
      if(button_down.is_held()){
        if(!down_held) select_cursor();
        down_held = true;
      } else down_held = false;
      if(button_left.is_held()) {
        if(!left_held) select_cursor();
        left_held = true;
      } else left_held = false;
      if(button_up.is_held()) {
        if(!up_held) select_cursor();
        up_held = true;
      } else up_held = false;

      if(m_state == NO_MOVES) break;
      if(m_state == WON) break;
      if(m_state == QUIT) break;
      if(m_state == HINT) hint();

      draw();
      write_image();
    }
    if(m_state == QUIT) return m_random_seed;
    draw_game_over();
    while(is_touched()){}
    return m_random_seed;
}
