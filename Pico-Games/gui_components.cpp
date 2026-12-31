//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2025
// filename: gui_components.cpp
// description: GUI components using ili9341 and buttons
// License: MIT
//

#include "gui_components.h"
// #include <cstdio>
// #include <cstring>
// #include <string>

// #include "buttons.h"
// #include "colours.h"
#include "font_16x12.h"
#include "font_8x5.h"
// #include "frame_buffer.h"
// #include "utils.h"

#define LOGGING

#ifdef LOGGING
#ifdef ARDUINO
#include <Arduino.h>
#define DEBUG_PRINTF(...) Serial.printf(__VA_ARGS__)
#else
#include <cstdio>
#define DEBUG_PRINTF(...) std::printf(__VA_ARGS__)
#endif
#else
#define DEBUG_PRINTF(...)
#endif

/*
// COLOUR SCHEME
static uint16_t BACKGROUND = COLOUR_BLACK;
static uint16_t ACTIVE_BORDER = COLOUR_ORANGE;
static uint16_t TEXT_ACTIVE = COLOUR_BLUE;
static uint16_t TEXT_INACTIVE = COLOUR_GREY;
static uint16_t TEXT_TITLE = COLOUR_WHITE;
static uint16_t BUTTON_TEXT = COLOUR_WHITE;
static uint16_t BUTTON_COLOUR = COLOUR_BLUE;
static uint16_t BUTTON_BORDER = COLOUR_WHITE;
static uint16_t BUTTON_INACTIVE = COLOUR_GREY;
static uint16_t BUTTON_INACTIVE_BORDER = COLOUR_LIGHTGREY;
static uint16_t MENU_ACTIVE = COLOUR_ORANGE;
static uint16_t MENU_INACTIVE = COLOUR_AQUA;

static const uint16_t DISPLAY_WIDTH = 320;
static const uint16_t DISPLAY_HEIGHT = 240;
static const int BUTTON_BAR_HEIGHT = 25;
*/

// Touch Press State Machine
///////////////////////////////////////////////////////////////////////////////

void c_touch_press::update_state()
{

  int16_t x, y, z;
  m_display->getPoint(x, y, z);

  m_pressed = false;
  m_released = false;
  if (m_state == UP) {
    if (m_display->touched()) {
      m_state = DOWN;
    }
  } else if (m_state == DOWN) {
    if (m_display->touched()) {
      int16_t z;
      m_display->getPoint(m_x, m_y, z);
      m_pressed = true;
      m_state = PRESSED;
    } else {
      m_state = UP;
    }
  } else if (m_state == PRESSED) {
    if (!m_display->touched()) {
      m_released = true;
      m_state = UP;
    }
  }
}

bool c_touch_press ::is_pressed()
{
  return m_pressed;
}

bool c_touch_press ::is_released()
{
  return m_released;
}

bool c_touch_press ::check_position(int x, int y, int w, int h)
{
  return m_x >= x && m_x <= (x + w) && m_y >= y && m_y <= (y + h);
}
