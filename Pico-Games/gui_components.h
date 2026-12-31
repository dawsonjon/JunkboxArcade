//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2025
// filename: sstv_encoder.h
// description: GUI components for ILI934X
// License: MIT
//

#ifndef __c_text_entry__
#define __c_text_entry__

// #include <cstddef>
// #include <cstdint>
// #include <string>

// #include "button.h"
#include "ili934x.h"

/*
enum e_state
{
  INACTIVE,
  INITIALISE,
  GETCHAR1_DRAW,
  GETCHAR1_GET,
  GETCHAR2_DRAW,
  GETCHAR2_GET,
  GETCHAR3_DRAW,
  GETCHAR3_GET,
  NEXT_CHAR,
  NEXT_CHAR_DRAW
};
struct s_messages
{
  char text[16][251];
};

void draw_button_bar(ILI934X* display, const char* btn1, const char* btn2, const char* btn3,
                     const char* btn4);
void draw_button_bar(ILI934X* display, const uint16_t* btn1, const uint16_t* btn2,
                     const uint16_t* btn3, const uint16_t* btn4);

const uint8_t NUM_MESSAGES = 16;
*/
class c_touch_press
{

  const uint8_t UP = 0;
  const uint8_t DOWN = 1;
  const uint8_t PRESSED = 2;

  ILI934X* m_display;
  uint8_t m_state = UP;
  int16_t m_x = 0, m_y = 0;
  bool m_pressed = false;
  bool m_released = false;

public:
  c_touch_press(ILI934X* display) : m_display(display) {}
  void update_state();
  bool is_pressed();
  bool is_released();
  bool check_position(int x, int y, int w, int h);
};

#endif
