//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2026
// filename: simple_ui.cpp
// description: A simpe ui for the Pi Pico using a touch based TFT and buttons

#include "simple_ui.h"
#include "button.h"
#include "colours.h"
#include "fonts.h"
#include "frame_buffer.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

// hardware specific functions to be provided by integrator
extern button button_left, button_right, button_up, button_down;
extern c_frame_buffer frame_buffer;
extern void write_image();
extern uint32_t get_millis();
extern bool is_touched();
extern void get_point(int16_t& x, int16_t& y);

const uint16_t BACKGROUND = COLOUR_GREY;
const uint16_t FOREGROUND = COLOUR_BLACK;

static void text_box_8x5(int x, int y, int w, int h, const char* text, uint16_t fg = FOREGROUND,
                         uint16_t bg = BACKGROUND)
{
  int text_width = strlen(text) * 6;
  int text_height = 8;
  int px = x + (w - text_width) / 2;
  int py = y + (h - text_height) / 2;
  frame_buffer.draw_string(px, py, font_8x5, text, COLOUR_BLACK);
}

static void text_box_16x12(int x, int y, int w, int h, const char* text, uint16_t fg = FOREGROUND,
                           uint16_t bg = BACKGROUND)
{
  int text_width = strlen(text) * 12;
  int text_height = 12;
  int px = x + (w - text_width) / 2;
  int py = y + (h - text_height) / 2;
  frame_buffer.draw_string(px, py, font_16x12, text, COLOUR_BLACK);
}

static void outline(uint16_t x, uint16_t y, uint16_t w, uint16_t h, bool inwards = true)
{
  if (inwards) {
    frame_buffer.draw_line(x - 1, y - 1, x + w, y - 1, COLOUR_BLACK, 128); // top
    frame_buffer.draw_line(x - 1, y - 1, x - 1, y + h, COLOUR_BLACK, 128); // left
    frame_buffer.draw_line(x + w, y - 1, x + w, y + h, COLOUR_WHITE, 128); // right
    frame_buffer.draw_line(x - 1, y + h, x + w, y + h, COLOUR_WHITE, 128); // bottom
  } else {
    frame_buffer.draw_line(x - 1, y - 1, x + w, y - 1, COLOUR_WHITE, 128); // top
    frame_buffer.draw_line(x - 1, y - 1, x - 1, y + h, COLOUR_WHITE, 128); // left
    frame_buffer.draw_line(x + w, y - 1, x + w, y + h, COLOUR_BLACK, 128); // right
    frame_buffer.draw_line(x - 1, y + h, x + w, y + h, COLOUR_BLACK, 128); // bottom
  }
}

c_button_window::c_button_window(int x, int y, int w, int h, const char* text, button& button,
                                 uint16_t bg = BACKGROUND, uint16_t fg = FOREGROUND,
                                 bool outline = true)
    : m_button(button)
{
  m_text = text;
  m_x = x;
  m_y = y;
  m_h = h;
  m_w = w;
  m_text = text;
  m_button = button;
  m_pressed = false;
  m_bg = bg;
  m_fg = fg;
  m_outline = outline;
}

void c_button_window::update()
{
  m_pressed = false;
  if (m_button.is_pressed())
    m_pressed = true;
  static bool held = false;
  static uint32_t last_touch = get_millis();
  int16_t x, y;
  get_point(x, y);
  if (is_touched() && (x > m_x) && (y > m_y) && (x < (m_x + m_w)) && (y < (m_y + m_h))) {
    last_touch = get_millis();
    if (!held)
      m_pressed = true;
    held = true;
  } else if (get_millis() - last_touch > 100)
    held = false;
}

void c_button_window::draw()
{
  const int padding = 2;
  if (!m_pressed && m_outline)
    outline(m_x + padding, m_y + padding, m_w - (2 * padding), m_h - (2 * padding), false);
  text_box_16x12(m_x, m_y, m_w, m_h, m_text, m_bg, m_fg);
}

// message box
c_message_box ::c_message_box(const char* title)
    : m_ok_button(10 + 3 * 300 / 4, 210, 300 / 4, 25, "Ok", button_up)
{
  m_title = title;
}

void c_message_box ::update()
{
  m_ok_button.update();
}

void c_message_box ::draw()
{
  frame_buffer.clear(BACKGROUND);
  text_box_16x12(10, 10, 300, 25, m_title);
  m_ok_button.draw();
}

// yes no box
c_yes_no_box ::c_yes_no_box(const char* title)
    : m_yes_button(10 + 2 * 300 / 4, 210, 300 / 4, 25, "Yes", button_down),
      m_no_button(10 + 3 * 300 / 4, 210, 300 / 4, 25, "No", button_up)
{
  m_title = title;
}

void c_yes_no_box ::update()
{
  m_yes_button.update();
  m_no_button.update();
}

void c_yes_no_box ::draw()
{
  frame_buffer.clear(BACKGROUND);
  text_box_16x12(10, 10, 300, 25, m_title);
  m_yes_button.draw();
  m_no_button.draw();
}

// window
c_window ::c_window(const char* title, const char* btn1, const char* btn2)
    : m_button1(10 + 0 * 300 / 4, 210, 300 / 4, 25, btn1, button_left),
      m_button2(10 + 1 * 300 / 4, 210, 300 / 4, 25, btn2, button_right),
      m_ok_button(10 + 2 * 300 / 4, 210, 300 / 4, 25, "Ok", button_down),
      m_cancel_button(10 + 3 * 300 / 4, 210, 300 / 4, 25, "Cancel", button_up)
{
  m_title = title;
  m_btn1 = btn1;
  m_btn2 = btn2;
}

void c_window ::update()
{
  m_button1.update();
  m_button2.update();
  m_ok_button.update();
  m_cancel_button.update();
}

void c_window ::draw()
{
  frame_buffer.clear(BACKGROUND);
  text_box_16x12(10, 5, 300, 20, m_title);
  outline(10, 35, 300, 170);
  m_button1.draw();
  m_button2.draw();
  m_ok_button.draw();
  m_cancel_button.draw();
}

c_menu ::c_menu(const char* title, const char* const* items, int num_items)
    : m_window(title, "Prev", "Next"), m_items(items), m_num_items(num_items)
{
}

void c_menu::update()
{
    m_window.update();

    static bool held = false;
    static uint32_t last_touch = get_millis();
    int16_t x, y;
    get_point(x, y);
    if (is_touched() && (x > m_x) && (y > m_y) && (x < (m_x + m_w)) && (y < (m_y + m_h))) {
      last_touch = get_millis();
      if (!held) {
        int item_on_screen = (y - m_y) / m_y_step;
        if ((item_on_screen + m_offset) < m_num_items)
          m_menu_item = item_on_screen + m_offset;
      }
      held = true;
    } else if (get_millis() - last_touch > 100)
      held = false;

    if (m_window.ok_is_pressed()) {
      m_selection = m_menu_item;
      m_ok = true;
    }

    if (m_window.cancel_is_pressed()) {
      m_cancel = true;
    }

    if (m_window.button1_is_pressed() && m_menu_item > 0) {
      m_menu_item--;
    }

    if (m_window.button2_is_pressed() && m_menu_item < m_num_items - 1) {
      m_menu_item++;
    }
    if (m_menu_item < m_offset) {
      m_offset--;
    }
    if (m_menu_item > m_offset + m_num_items_on_screen - 1) {
      m_offset++;
    }
}

void c_menu::draw()
{
  m_window.draw();
  for (uint8_t idx = 0; idx < m_num_items_on_screen; ++idx) {
    const uint8_t menu_item_index = idx + m_offset;
    if (menu_item_index < m_num_items) {
      const bool active = m_menu_item == menu_item_index;
      text_box_16x12(m_x, m_y + idx * m_y_step, m_w, m_y_step, m_items[menu_item_index]);
      if (active) {
        frame_buffer.draw_rect(m_x, m_y + idx * m_y_step, m_w, m_y_step, COLOUR_PURPLE);
        frame_buffer.fill_rect(m_x, m_y + idx * m_y_step, m_w, m_y_step, COLOUR_WHITE, 64);
      }
    }
  }
}

c_key::c_key(int x, int y, int w, int h, const char* text)
{
  m_text = text;
  m_x = x;
  m_y = y;
  m_h = h;
  m_w = w;
  m_text = text;
  m_pressed = false;
}

void c_key::update()
{
  m_pressed = false;
  static bool held = false;
  static uint32_t last_touch = get_millis();
  int16_t x, y;
  get_point(x, y);
  if (is_touched() && (x > m_x) && (y > m_y) && (x < (m_x + m_w)) && (y < (m_y + m_h))) {
    last_touch = get_millis();
    if (!held)
      m_pressed = true;
    held = true;
  } else if (get_millis() - last_touch > 100)
    held = false;
}

void c_key::draw()
{
  const int padding = 2;
  if (!m_pressed)
    outline(m_x + padding, m_y + padding, m_w - (2 * padding), m_h - (2 * padding), false);
  text_box_16x12(m_x, m_y, m_w, m_h, m_text);
}

static c_key keys[] = {
    c_key(10 + 0 * 300 / 10, 90, 30, 30, "Q"),  c_key(10 + 1 * 300 / 10, 90, 30, 30, "W"),
    c_key(10 + 2 * 300 / 10, 90, 30, 30, "E"),  c_key(10 + 3 * 300 / 10, 90, 30, 30, "R"),
    c_key(10 + 4 * 300 / 10, 90, 30, 30, "T"),  c_key(10 + 5 * 300 / 10, 90, 30, 30, "Y"),
    c_key(10 + 6 * 300 / 10, 90, 30, 30, "U"),  c_key(10 + 7 * 300 / 10, 90, 30, 30, "I"),
    c_key(10 + 8 * 300 / 10, 90, 30, 30, "O"),  c_key(10 + 9 * 300 / 10, 90, 30, 30, "P"),

    c_key(25 + 0 * 300 / 10, 120, 30, 30, "A"), c_key(25 + 1 * 300 / 10, 120, 30, 30, "S"),
    c_key(25 + 2 * 300 / 10, 120, 30, 30, "D"), c_key(25 + 3 * 300 / 10, 120, 30, 30, "F"),
    c_key(25 + 4 * 300 / 10, 120, 30, 30, "G"), c_key(25 + 5 * 300 / 10, 120, 30, 30, "H"),
    c_key(25 + 6 * 300 / 10, 120, 30, 30, "J"), c_key(25 + 7 * 300 / 10, 120, 30, 30, "K"),
    c_key(25 + 8 * 300 / 10, 120, 30, 30, "L"),

    c_key(40 + 0 * 300 / 10, 150, 30, 30, "Z"), c_key(40 + 1 * 300 / 10, 150, 30, 30, "X"),
    c_key(40 + 2 * 300 / 10, 150, 30, 30, "C"), c_key(40 + 3 * 300 / 10, 150, 30, 30, "V"),
    c_key(40 + 4 * 300 / 10, 150, 30, 30, "B"), c_key(40 + 5 * 300 / 10, 150, 30, 30, "N"),
    c_key(40 + 6 * 300 / 10, 150, 30, 30, "M"),

    c_key(55 + 0 * 30, 180, 90, 30, " "),        c_key(55 + 3 * 30, 180, 60, 30, "OK"),
    c_key(55 + 5 * 30, 180, 60, 30, "DEL")};
static const int num_keys = sizeof(keys) / sizeof(keys[0]);

c_keyboard ::c_keyboard(const char* title)
{
  m_title = title;
}

static int key_selection = 0;
static bool simulated_press(int i) {
  return i==key_selection && (button_up.is_pressed() || button_down.is_pressed());
}

void c_keyboard ::update()
{
  for (int i = 0; i < num_keys; i++) {
    keys[i].update();
    if (keys[i].is_pressed() || simulated_press(i)) {
      if (i == num_keys - 1) { // DEL
        if (m_cursor > 0 && m_string != NULL) {
          m_cursor--;
          m_string[m_cursor] = 0;
        }
      } else if (i == num_keys - 2) { // OK
        if (m_cursor > 0 && m_string != NULL) {
          m_ok = true;
        }
      } else {
        if (m_cursor < m_length - 3 && m_string != NULL) {
          m_string[m_cursor] = keys[i].get_char();
          m_cursor++;
          m_string[m_cursor] = 0;
        }
      }
    }
  }

  if(button_right.is_pressed()) {key_selection++;}
  if(button_left.is_pressed()) {key_selection--;}
  if(key_selection > num_keys-1) key_selection = 0;
  if(key_selection < 0) key_selection = num_keys-1;
}

void c_keyboard ::draw()
{
  frame_buffer.clear(BACKGROUND);
  text_box_16x12(10, 10, 300, 25, m_title);
  if (m_string != NULL)
    text_box_16x12(10, 40, 300, 25, m_string);
  outline(10, 40, 300, 25);
  for (int i = 0; i < num_keys; i++)
    keys[i].draw();
  for (int i = 0; i < num_keys; i++){
    if(key_selection == i){
      frame_buffer.draw_rect(keys[i].m_x, keys[i].m_y, keys[i].m_w, keys[i].m_h, COLOUR_RED);
      frame_buffer.fill_rect(keys[i].m_x, keys[i].m_y, keys[i].m_w, keys[i].m_h, COLOUR_WHITE, 64);
    }
  }
}

//picture menu
c_picture_menu ::c_picture_menu(const char* title, const s_image items[], int num_items)
    : m_window(title, "Prev", "Next"), m_items(items), m_num_items(num_items)
{
}

void c_picture_menu::update()
{
  m_window.update();

  static bool held = false;

  if (m_window.ok_is_pressed()) {
    m_selection = m_menu_item;
    m_ok = true;
  }

  if (m_window.cancel_is_pressed()) {
    m_cancel = true;
  }

  if (m_window.button1_is_pressed() && m_menu_item > 0) {
    m_menu_item--;
  }

  if (m_window.button2_is_pressed() && m_menu_item < m_num_items - 1) {
    m_menu_item++;
  }

}

void c_picture_menu::draw()
{
  m_window.draw();
  frame_buffer.fill_rect(10, 35, 300, 170, COLOUR_BLACK);
  s_image image = m_items[m_menu_item];
  for (int yy = 0; yy < image.height; yy++) {
    for (int xx = 0; xx < image.width; xx++) {
      uint16_t pixel = image.palette[image.image[yy * image.width + xx]];
      frame_buffer.set_pixel(xx+m_x, yy+m_y, pixel);

    }
  }
}
