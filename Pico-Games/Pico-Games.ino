//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
//                                  |___/
//
// Copyright (c) Jonathan P Dawson 2026
// filename: Pico-Games.ino
// description: Junkbox Arcade is a collection of simple games for the Pi Pico
// License: MIT
//


#include <EEPROM.h>

#include "fonts.h"
#include "ili934x.h"
#include "frame_buffer.h"
#include "button.h"
#include "games.h"


//CONFIGURATION SECTION
///////////////////////////////////////////////////////////////////////////////

#define PIN_MISO     12 //not used by TFT but part of SPI bus
#define PIN_CS       13
#define PIN_CS_TOUCH 10
#define PIN_SCK      14
#define PIN_MOSI     15
#define PIN_DC       11
#define SPI_PORT     spi1
#define TOUCH        0 //Set this to 1 if you have touch screen hardware
//#define PIN_PTT      16
#define DISPLAY_SPEED 75000000
#define TOUCH_SPEED 2000000

//#define ROTATION R0DEG
//#define ROTATION R90DEG
//#define ROTATION R180DEG
#define ROTATION R270DEG
//#define ROTATION MIRRORED0DEG
//#define ROTATION MIRRORED90DEG
//#define ROTATION MIRRORED180DEG
//#define ROTATION MIRRORED270DEG

//#define INVERT_COLOURS false
#define INVERT_COLOURS true

#define INVERT_DISPLAY false
//#define INVERT_DISPLAY true

#define DISPLAY_TYPE 0 //ILI934x 320x240 TFT DIsplay
//#define DISPLAY_TYPE 1 //ILI934x (driver 2) 320x240 TFT DIsplay

#if DISPLAY_TYPE == 0
  const uint16_t width = 320u;
  const uint16_t height = 240u;
  e_display_type display_type = ILI9341;
#elif DISPLAY_TYPE == 1
  const uint16_t width = 320u;
  const uint16_t height = 240u;
  e_display_type display_type = ILI9341_2;
#endif

ILI934X *display;
button button_up(17);
button button_down(20);
button button_right(21);
button button_left(22);
uint16_t buffer_image[320][240];
c_frame_buffer frame_buffer(static_cast<uint16_t*>(buffer_image[0]), 320, 240);
void write_image(){
  display->writeImage(0, 0, 320, 240, (uint16_t*)buffer_image);
}
uint32_t get_millis(){
  return millis();
}
bool is_touched(){
  return display->touched();
}
void get_point(int16_t &x, int16_t &y){
  int16_t z;
  display->getPoint(x, y, z);
}


struct s_settings {
  s_game_settings game_settings;
  s_touchcal touchcal;
  bool has_touchcal = false;
};

s_settings settings = {
 //game settings
 {
    //players
    {
      "Player 1",
      "Player 2",
      "Player 3",
      "Player 4",
      "Player 5",
      "Player 6",
      "Player 7",
      "Player 8",
      "Player 9",
      "Player 10",
    },

    //tetris settings
    {{
      {"Player X", 64000},
      {"Player X", 32000},
      {"Player X", 16000},
      {"Player X", 8000},
      {"Player X", 4000},
      {"Player X", 2000},
      {"Player X", 1000},
      {"Player X", 100},
      {"Player X", 10},
      {"Player X", 1},
    }},

    // snake settings
    {{
      {"Player X", 64000},
      {"Player X", 32000},
      {"Player X", 16000},
      {"Player X", 8000},
      {"Player X", 4000},
      {"Player X", 2000},
      {"Player X", 1000},
      {"Player X", 100},
      {"Player X", 10},
      {"Player X", 1},
    }},

    // terrorform settings
    {{
      {"Player X", 64000},
      {"Player X", 32000},
      {"Player X", 16000},
      {"Player X", 8000},
      {"Player X", 4000},
      {"Player X", 2000},
      {"Player X", 1000},
      {"Player X", 100},
      {"Player X", 10},
      {"Player X", 1},
    }},

    // invaderoids settings
    {{
      {"Player X", 64000, 10},
      {"Player X", 32000, 9},
      {"Player X", 16000, 8},
      {"Player X", 8000, 7},
      {"Player X", 4000, 6},
      {"Player X", 2000, 5},
      {"Player X", 1000, 4},
      {"Player X", 100, 3},
      {"Player X", 10, 2},
      {"Player X", 1, 1},
    }}

  },
  {0.0, 0.0, 0.0, 0.0}, //touchcal
  false //has_touchcal
};

char *player = NULL;

void setup() {
  Serial.begin(115200);
  //while (!Serial) delay(1);  // wait for serial port to connect.

  Serial.println("PicoGames Copyright (C) Jonathan P Dawson 2026");
  Serial.println("github: https://github.com/dawsonjon/101Things");
  Serial.println("docs: 101-things.readthedocs.io");

  gpio_init(17); gpio_set_dir(17, GPIO_IN);  gpio_pull_up(17);
  gpio_init(20); gpio_set_dir(20, GPIO_IN);  gpio_pull_up(20);
  gpio_init(21); gpio_set_dir(21, GPIO_IN);  gpio_pull_up(21);
  gpio_init(22); gpio_set_dir(22, GPIO_IN);  gpio_pull_up(22);
  pinMode(LED_BUILTIN, OUTPUT);

  EEPROM.begin(8192);
  load();
  configure_display();
}


void loop() {
  do{
    srand(analogRead(A0));
    play_games(settings.game_settings);
    save();
  } while (play_again());
}

///////////////////////////////////////////////////////////////////////////////
//Non-Volatile Storage

const int version = 601;

void load() {
  uint32_t settings_stored = 0;
  EEPROM.get(0, settings_stored);
  if(settings_stored == version){
    uint32_t address = 4;
    EEPROM.get(address, settings);
  }
}

void save() {
  uint32_t address = 4;
  EEPROM.put(address, settings);
  uint32_t settings_stored = 0;
  EEPROM.get(0, settings_stored);
  if(settings_stored != version){ EEPROM.put(0, version); }
  EEPROM.commit();
}

///////////////////////////////////////////////////////////////////////////////
//Display Configuration
void configure_display()
{
  spi_init(SPI_PORT, 75000000);
  gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
  gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
  gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
  gpio_init(PIN_CS);
  gpio_set_dir(PIN_CS, GPIO_OUT);
  gpio_init(PIN_DC);
  gpio_set_dir(PIN_DC, GPIO_OUT);
  display = new ILI934X(SPI_PORT, PIN_CS, PIN_DC, width, height);
  display->init(ROTATION, INVERT_COLOURS, INVERT_DISPLAY, display_type, DISPLAY_SPEED);
  display->powerOn(true);
  display->clear();
  #if TOUCH
    display->init_touchscreen(PIN_CS_TOUCH, TOUCH_SPEED);
    if(settings.has_touchcal) {
      display->set_touch_calibration(settings.touchcal);
    } else {
      display->drawString(94, 80, font_16x12, "Calibration", COLOUR_GREEN, COLOUR_BLACK);
      display->drawString(46, 100, font_16x12, "(Touch Each Circle)", COLOUR_GREEN, COLOUR_BLACK);
      display->touch_calibrate();
      settings.touchcal = display->get_touch_calibration();
      settings.has_touchcal = true;
      save();
    }
  #endif
}
