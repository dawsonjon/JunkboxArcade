#pragma once

// #include "fonts.h"
#include "button.h"
// #include "colours.h"
// #include "frame_buffer.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

class c_button_window
{

  const char* m_text;
  int m_w, m_h, m_x, m_y;
  button& m_button;
  bool m_pressed;
  uint16_t m_bg;
  uint16_t m_fg;
  bool m_outline;

public:
  c_button_window(int x, int y, int w, int h, const char* text, button& button, uint16_t bg,
                  uint16_t fg, bool outline);

  void update();
  void draw();
  bool is_pressed() { return m_pressed; }
};

class c_window
{

  const char* m_title;
  const char* m_btn1;
  const char* m_btn2;

  c_button_window m_button1;
  c_button_window m_button2;
  c_button_window m_ok_button;
  c_button_window m_cancel_button;

public:
  c_window(const char* title, const char* btn1, const char* btn2);

  void update();
  void draw();

  bool ok_is_pressed() { return m_ok_button.is_pressed(); }
  bool cancel_is_pressed() { return m_cancel_button.is_pressed(); }
  bool button1_is_pressed() { return m_button1.is_pressed(); }
  bool button2_is_pressed() { return m_button2.is_pressed(); }
};

class c_key
{

  const char* m_text;
  bool m_pressed;

public:
  int m_w, m_h, m_x, m_y;
  c_key(int x, int y, int w, int h, const char* text);

  void update();
  void draw();
  bool is_pressed() { return m_pressed; }
  char get_char() { return m_text[0]; }
};

class c_keyboard
{

  const char* m_title;
  int m_cursor = 0;
  int m_length = 16;
  char* m_string = NULL;
  bool m_ok = false;

public:
  c_keyboard(const char* title);

  void update();
  void draw();

  void set_string(char* string, int length)
  {
    m_string = string;
    m_length = std::min(length, 20);
    m_cursor = strnlen(string, length);
  }
  bool is_ok()
  {
    return m_ok;
    m_ok = false;
  }
};

class c_message_box
{

  const char* m_title;

  c_button_window m_ok_button;

public:
  c_message_box(const char* title);

  void update();
  void draw();

  bool ok_is_pressed() { return m_ok_button.is_pressed(); }
};

class c_yes_no_box
{

  const char* m_title;

  c_button_window m_yes_button;
  c_button_window m_no_button;

public:
  c_yes_no_box(const char* title);

  void update();
  void draw();

  bool yes_is_pressed() { return m_yes_button.is_pressed(); }
  bool no_is_pressed() { return m_no_button.is_pressed(); }
};

class c_menu
{

  c_window m_window;
  const char* const* m_items;

  bool m_ok = false;
  bool m_cancel = false;
  int m_selection = 0;
  int m_menu_item = 0;
  int m_num_items = 0;
  int m_offset = 0;
  const int m_num_items_on_screen = 8;

  const int m_x = 10;
  const int m_y = 40;
  const int m_y_step = 20;
  const int m_w = 300;
  const int m_h = 170;

public:
  c_menu(const char* title, const char* const* items, int num_items);
  void update();
  void draw();
  int get_selection() { return m_selection; }
  int get_ok()
  {
    return m_ok;
    m_ok = false;
  }
  int get_cancel()
  {
    return m_cancel;
    m_cancel = false;
  }
};

struct s_image
{
  const uint8_t* image;
  const uint16_t* palette;
  const uint16_t width;
  const uint16_t height;
};

class c_picture_menu
{

  c_window m_window;
  const s_image* m_items;

  bool m_ok = false;
  bool m_cancel = false;
  int m_selection = 0;
  int m_menu_item = 0;
  int m_num_items = 0;

  const int m_x = 45;
  const int m_y = 35;
  const int m_w = 240;
  const int m_h = 180;

public:
  c_picture_menu(const char* title, const s_image items[], int num_items);
  void update();
  void draw();
  int get_selection() { return m_selection; }
  int get_ok()
  {
    return m_ok;
    m_ok = false;
  }
  int get_cancel()
  {
    return m_cancel;
    m_cancel = false;
  }
};
