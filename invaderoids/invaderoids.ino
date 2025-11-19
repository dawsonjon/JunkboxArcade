//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: invaderoids.ino
// description: Retro-Style Arcade for Pi-Pico and ILI9341
// License: MIT
//

#include <EEPROM.h>
#include "hardware/spi.h"
#include "ili934x.h"
#include "game.h"
#include "ram_monitor.h"


//CONFIGURATION SECTION
///////////////////////////////////////////////////////////////////////////////

#define PIN_MISO 12 //not used by TFT but part of SPI bus
#define PIN_CS   13
#define PIN_SCK  14
#define PIN_MOSI 15 
#define PIN_DC   11
#define SPI_PORT spi1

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

#define DISPLAY_TYPE 0 //ILI934x 320x240 TFT Display
//#define DISPLAY_TYPE 1 //ILI934x (driver 2) 320x240 TFT Display

#if DISPLAY_TYPE == 0
  const uint16_t width = 320u;
  const uint16_t height = 240u;
  e_display_type display_type = ILI9341;
#elif DISPLAY_TYPE == 1
  const uint16_t width = 320u;
  const uint16_t height = 240u;
  e_display_type display_type = ILI9341_2
#endif



ILI934X *display;

class c_pico_game : public c_game
{

  ILI934X *m_display;

  public:
  c_pico_game(ILI934X *display, uint16_t * buffer, uint16_t width, uint16_t height, uint32_t cpu_freq) :
    m_display(display),
    c_game(buffer, width, height, cpu_freq)
  {
    EEPROM.begin(512);
  }

  private:

  // Write vector to EEPROM
  void save_scores() {
    //save settings to EEPROM
    uint32_t address = 4;
    for(uint8_t idx=0; idx<10; idx++)
    {
      EEPROM.put(address, m_scores[idx]);
      address += sizeof(s_score);
    }
    for(uint8_t i=0; i<10; i++)
    {
      for(uint8_t j=0; j<10; j++)
      {
        EEPROM.put(address, m_players[i][j]);
        address += sizeof(char);
      }
    }
    uint32_t scores_stored = 0;
    EEPROM.get(0, scores_stored);
    if(scores_stored != 124) EEPROM.put(0, 124);
    EEPROM.commit();

  }

  // Read vector from EEPROM
  void load_scores() {
    //read settings from EEPROM
    uint32_t scores_stored = 0;
    EEPROM.get(0, scores_stored);
    if(scores_stored == 124){
      Serial.println("scores found loading");
      uint32_t address = 4;
      for(uint8_t idx=0; idx<10; idx++)
      {
        EEPROM.get(address, m_scores[idx]);
        address += sizeof(s_score);
      }
      for(uint8_t i=0; i<10; i++)
      {
        for(uint8_t j=0; j<10; j++)
        {
          EEPROM.get(address, m_players[i][j]);
          address += sizeof(char);
        }
      }
    }
    //default values
    else
    {
      Serial.println("no scores found using defaults");
      m_scores[0] = {"Unknown", 1000, 9};
      m_scores[1] = {"Unknown", 2000, 9};
      m_scores[2] = {"Unknown", 3000, 9};
      m_scores[3] = {"Unknown", 4000, 9};
      m_scores[4] = {"Unknown", 5000, 9};
      m_scores[5] = {"Unknown", 6000, 9};
      m_scores[6] = {"Unknown", 7000, 9};
      m_scores[7] = {"Unknown", 8000, 9};
      m_scores[8] = {"Unknown", 9000, 9};
    }
  }

  void update_display()
  {
    m_display->writeImage(0, 0, m_width, m_height, m_buffer);
  }

};


void setup() {
  Serial.begin(115200);
  RamMonitor::paintStack();
  //while(!Serial){}
  configure_display();
  Serial.println("Pico Planetarium (C) Jonathan P Dawson 2025");
  Serial.println("github: https://github.com/dawsonjon/101Things");
  Serial.println("docs: 101-things.readthedocs.io");
}

uint16_t image[width][height];
void loop()
{
  
  c_pico_game game(display, (uint16_t*)image, width, height, rp2040.f_cpu());
  game.run();

}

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
  display->init(ROTATION, INVERT_COLOURS, INVERT_DISPLAY, display_type);
  display->powerOn(true);
  display->clear();
}

