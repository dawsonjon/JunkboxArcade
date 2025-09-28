#include "bullet.h"
#include "game.h"
#include "images.h"

#include <cmath>

#include "Arduino.h"

c_asteroid :: c_asteroid(c_game &game):
game(game) 
{
    x = 0;
    y = 0;
    active = false;
    last_asteroid = 0;
}

void c_asteroid :: update() {

  if(game.m_frame_count - last_asteroid > 20*5)
  {
    x = rand() % game.m_width;
    dx = (int16_t)rand() % 3;
    y = 0;

    active = true;
    last_asteroid = game.m_frame_count;
    game.sound_generator.noises.emplace_back(2000, 4, 16, 1000, 1);
  }
  y += 6;
  x += dx;
  if (y < 0 || y > game.m_height) active = false;

}

void c_asteroid :: draw() {
    if (active) {
      game.m_frame_buffer.draw_image(x, y, 16, 16, fireball);
    }
}

c_guardian :: c_guardian(c_game &game):
game(game) 
{
    x = 0;
    y = 0;
    active = false;
    last_asteroid = 0;
}

void c_guardian :: update() {

  if(!active && game.m_frame_count - last_asteroid > 10*5)
  {

    x = rand() % game.m_width;
    dx = (int16_t)rand() % 3;
    y = 0;

    active = true;
    last_asteroid = game.m_frame_count;
    game.sound_generator.noises.emplace_back(2000, 4, 16, 1000, 1);
  }
  y += 6;
  x += dx;
  if (y < 0 || y > game.m_height) active = false;

}

void c_guardian :: draw() {
  if (active) {
    game.m_frame_buffer.draw_image(x, y, 16, 16, guardian);
  } else if(explode_count) {
    const uint16_t* explosion[] = {explode2, explode2, explode1, explode1};
    game.m_frame_buffer.draw_image(x, y, 16, 12, explosion[explode_count-1]);
    explode_count--;
  }
}

void c_guardian :: explode()
{
  explode_count = 4;
}

c_dive_bomber :: c_dive_bomber(c_game &game):
game(game) 
{
    x = 0;
    y = 0;
    active = false;
    last_asteroid = 0;
}

void c_dive_bomber :: update() {

  if(!active && game.m_frame_count - last_asteroid > 10*5)
  {
    Serial.println("dive bomber");

    x = rand() % game.m_width;
    y = 0;

    active = true;
    last_asteroid = game.m_frame_count;
    game.sound_generator.noises.emplace_back(2000, 4, 16, 1000, 1);
  }
  y += 6;
  x = game.m_width/2 + 50*sin(3*2*M_PI*y/game.m_height);
  if (y < 0 || y > game.m_height) active = false;

}

void c_dive_bomber :: draw() {
  if (active) {
    game.m_frame_buffer.draw_rect(x, y, 16, 16, COLOUR_RED);
    //game.m_frame_buffer.draw_image(x, y, 16, 16, guardian);
  }
}