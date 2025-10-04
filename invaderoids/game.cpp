#include <cstdio>
#include <Arduino.h>
#include <EEPROM.h>

#include "game.h"
#include "player.h"
#include "enemy.h"
#include "bullet.h"
#include "sounds.h"
#include "tunes.h"
#include "images.h"
#include "font_8x5.h"
#include "font_16x12.h"
#include "ili934x.h"

static uint16_t colours[10] = {COLOUR_MAROON, COLOUR_RED, COLOUR_ORANGE, COLOUR_YELLOW, COLOUR_GREEN, COLOUR_LIME, COLOUR_AQUA, COLOUR_BLUE, COLOUR_NAVY, COLOUR_PURPLE};

int c_game :: count_enemies_alive() {
    int c = 0;
    for (auto &e : m_enemies) if (e.alive) c++;
    return c;
}

uint16_t c_game :: gray_color(int brightness) {
    return m_frame_buffer.colour565(brightness, brightness, brightness);
}

void c_game :: init_stars() {
  m_stars.clear();
  for (int i = 0; i < m_num_stars; i++) {
      s_star s;
      s.x = rand() % m_width;
      s.y = rand() % m_height;
      s.speed = 1 + (rand() % 3);  // parallax
      s.baseBright = 8 + rand() % 24; // baseline brightness
      s.color = gray_color(s.baseBright*8);
      m_stars.push_back(s);
  }
}

void c_game :: update_stars() {
  for (auto &s : m_stars) {
    // scroll down
    s.y += s.speed;
    if (s.y >= m_height) {
      s.y = 0;
      s.x = rand() % m_width;
      s.baseBright = 8 + rand() % 24;
    }

    // twinkle chance
    if ((rand() % 50) == 0) { // ~1 in 50 chance per frame
      int flicker = (rand() % 7) - 3; // -3..+3
      int b = s.baseBright + flicker;
      if (b < 0) b = 0;
      if (b > 31) b = 31;
      s.color = gray_color(b*8);
    }
  }
}

void c_game :: draw_stars() {
  for (auto &s : m_stars) {
    m_frame_buffer.set_pixel(s.x, s.y, s.color);
  }
}

void c_game :: enemy_fire() {
  for (auto &b : m_player_bullets) b.update();
  for (auto &b : m_enemy_bullets) b.update();

  if (count_enemies_alive() == 0) return;
  if (m_frame_count-m_last_enemy_shot < m_enemy_rate_of_fire) return; //1 second
  m_last_enemy_shot = m_frame_count;

  // Pick a random enemy that is still alive
  int idx;
  while(1){
    idx = rand() % m_enemies.size();
    if(m_enemies[idx].alive) break;
  }

  m_enemy_bullets.emplace_back(
    *this,
    m_enemies[idx].x + ENEMY_WIDTH / 2,
    m_enemies[idx].y + ENEMY_HEIGHT,
    +4,   // moves downward
    COLOUR_ORANGE
  );

  sound_generator.tones.emplace_back(200, 200, 1000, 600, square_wave, 2);
  sound_generator.tones.emplace_back(202, 202, 1000, 600, square_wave, 2);
  sound_generator.noises.emplace_back(1000, 4, 16, 300, 2);
}

void c_game :: setup_game() {
    m_enemies.clear();
    m_enemy_bullets.clear();
    m_player_bullets.clear();
    for (int row = 0; row < m_num_rows; row++) {
        for (int col = 0; col < 8; col++) {
            m_enemies.emplace_back(*this, col * 24 + 10, row * 20 + 40, row);
        }
    }
    m_player_lives = 3;
    m_enemy_dir = 1;
    m_current_row = 0;
    m_last_enemy_move = 0;
    m_last_enemy_shot = 0;
    m_total_score = 0;
    m_tranche = 1;
    m_level = 1;
    init_stars();
    set_difficulty();
}

void c_game :: move_enemies() {

  if (m_frame_count - m_last_enemy_move < count_enemies_alive()*4/m_enemies.size()) return;
  m_last_enemy_move = m_frame_count;

  bool can_move = true;
  for (auto &e : m_enemies) {
    if (e.alive && e.row == m_current_row) {
      if(m_enemy_dir > 0) {
        if (e.x + ENEMY_WIDTH + m_enemy_speed >= m_width) {
          can_move = false;
        }
      } else {
        if (e.x - m_enemy_speed < 0) {
          can_move = false;
        }
      }
    }
  }

  // If edge hit → reverse and drop entire block down
  if(!can_move) {
    m_enemy_dir *= -1;
    for (auto &e : m_enemies) {
        if (e.alive && !can_move) e.y += m_enemy_y; 
    }
  }

  for (auto &e : m_enemies) {
    if (e.alive && e.row == m_current_row) {
      e.x += m_enemy_dir * m_enemy_speed;
    }
  }

  // Next row for next tick
  m_current_row++;
  if (m_current_row >= m_num_rows) m_current_row = 0;

}

void c_game :: insert_high_score(const char name[], int score, int level) {
    s_score score_struct;
    score_struct.level = level;
    score_struct.score = score;
    strncpy(score_struct.name, name, 10);
    
    m_scores.push_back(score_struct);

    // Sort descending by score, tie-breaker: higher level first
    std::sort(m_scores.begin(), m_scores.end(),
              [](const s_score &a, const s_score &b) {
                  if (a.score != b.score)
                      return a.score > b.score;
                  return a.level > b.level;
              });

    // Keep only top 10
    if (m_scores.size() > 10) {
        m_scores.resize(10);
    }

    save_scores();
}

void c_game :: run() {


  //char s[20];
 //c_button* buttons[] = {&m_left_button, &m_right_button, &m_pause_button, &m_fire_button};
  //text_entry(s, 20, buttons, m_display);

  EEPROM.begin(512);
  load_scores();

  c_track next_jingle(sound_generator, Next, sizeof(Next)/sizeof(note_t), sin_wave, 2);
  c_track start_jingle(sound_generator, Start, sizeof(Start)/sizeof(note_t), sin_wave, 2);
  c_track killed_jingle(sound_generator, Killed, sizeof(Killed)/sizeof(note_t), sin_wave, 2);

  uint8_t fire_repeat = 0;

  while(1)
  {
    setup_game();
    splash_screen();  
    splash_screen2();
    choose_player();  
    start_jingle.play();
    
    do {
      
      uint32_t t0 = millis();
      if(m_pause_button.is_pressed()) pause();
      m_frame_buffer.clear(COLOUR_BLACK);

      // --- Input ---
      if (m_left_button.is_pressed()||m_left_button.is_held()) {
          m_player.moveLeft();
      }
      if (m_right_button.is_pressed()||m_right_button.is_held()) {
          m_player.moveRight();
      }
      if (m_fire_button.is_pressed()) {
        m_player_bullets.emplace_back(*this, m_player.x + PLAYER_WIDTH/2, m_player.y, -5, COLOUR_CYAN);
        sound_generator.tones.emplace_back(1000, 400, 1000, 500, square_wave, 2);
      }
      if (m_fire_button.is_held()) {
        if(!fire_repeat--){
          m_player_bullets.emplace_back(*this, m_player.x + PLAYER_WIDTH/2, m_player.y, -5, COLOUR_CYAN);
          sound_generator.tones.emplace_back(1000, 400, 1000, 500, square_wave, 2);
          fire_repeat = 3;
        }
      }

      
  
      enemy_fire();
      collision_detection(killed_jingle);
      update_stars();
      asteroid.update();
      guardian.update();
      dive_bomber.update();
      move_enemies();
      draw();
      m_display->writeImage(0, 0, m_width, m_height, m_buffer);    

      if (!count_enemies_alive()) next_level(next_jingle);    

      start_jingle.run();
      killed_jingle.run();
      next_jingle.run();
      sound_generator.run();

      //Serial.print("refresh: ");
      //Serial.println(millis()-t0);
      m_frame_count++;

    } while(!is_game_over());
    game_over_screen();
    high_score_screen();
  }
}

void c_game :: collision_detection(c_track &killed_jingle)
{
  // Player bullet hitting enemy
  for (auto &e : m_enemies) {
      for (auto &b : m_player_bullets) {
          if (b.active && e.alive &&
              b.x >= e.x && b.x <= e.x + ENEMY_WIDTH &&
              b.y >= e.y && b.y <= e.y + ENEMY_HEIGHT) {
              e.alive = false;
              e.explode();
              m_total_score += e.score;
              sound_generator.tones.emplace_back(100, 110, 1000, 200, square_wave, 2);
              sound_generator.noises.emplace_back(1000, 4, 16, 500, 2);  
              b.active = false;
          }
      }
  }

  // Player bullet hitting guardian
  for (auto &b : m_player_bullets) {
      if (b.active && guardian.active &&
          b.x >= guardian.x && b.x <= guardian.x + ENEMY_WIDTH &&
          b.y >= guardian.y && b.y <= guardian.y + ENEMY_HEIGHT) {
          guardian.active = false;
          guardian.explode();
          sound_generator.tones.emplace_back(100, 110, 1000, 200, square_wave, 2);
          sound_generator.noises.emplace_back(1000, 4, 16, 500, 2);  
      }
  }

  // Player bullet hitting dive bomber
  for (auto &b : m_player_bullets) {
      if (b.active && dive_bomber.active &&
          b.x >= dive_bomber.x && b.x <= dive_bomber.x + ENEMY_WIDTH &&
          b.y >= dive_bomber.y && b.y <= dive_bomber.y + ENEMY_HEIGHT) {
          dive_bomber.active = false;
          dive_bomber.explode();
          m_total_score += 50;
          sound_generator.tones.emplace_back(100, 110, 1000, 200, square_wave, 2);
          sound_generator.noises.emplace_back(1000, 4, 16, 500, 2);  
      }
  }

  //asteroid hitting enemy
  for (auto &e : m_enemies) {
    if (asteroid.active && e.alive &&
        asteroid.x >= e.x && asteroid.x <= e.x + ENEMY_WIDTH &&
        asteroid.y >= e.y && asteroid.y <= e.y + ENEMY_HEIGHT) {
        e.alive = false;
        e.explode();
        sound_generator.tones.emplace_back(100, 110, 1000, 200, square_wave, 2);
        sound_generator.noises.emplace_back(1000, 4, 16, 500, 2);  
    }
  }  

  // Enemy bullet hitting player
  for (auto &b : m_enemy_bullets) {
      if (b.active &&
          b.x >= m_player.x && b.x <= m_player.x + PLAYER_WIDTH &&
          b.y >= m_player.y && b.y <= m_player.y + PLAYER_HEIGHT) {
          b.active = false;
          m_player_lives--;
          m_player.explode();
          sound_generator.tones.emplace_back(100, 110, 1000, 200, square_wave, 2);
          sound_generator.noises.emplace_back(1000, 4, 16, 500, 2);
          killed_jingle.play();
      }
  }

  // Asteroid hitting player
  if (asteroid.active &&
      asteroid.x >= m_player.x && asteroid.x <= m_player.x + PLAYER_WIDTH &&
      asteroid.y >= m_player.y && asteroid.y <= m_player.y + PLAYER_HEIGHT) {
      asteroid.active = false;
      m_player_lives--;
      m_player.explode();
      sound_generator.tones.emplace_back(100, 110, 1000, 200, square_wave, 2);
      sound_generator.noises.emplace_back(1000, 4, 16, 500, 2);
      killed_jingle.play();
  }

  // Asteroid hitting player
  if (dive_bomber.active &&
      dive_bomber.x >= m_player.x && dive_bomber.x <= m_player.x + PLAYER_WIDTH &&
      dive_bomber.y >= m_player.y && dive_bomber.y <= m_player.y + PLAYER_HEIGHT) {
      dive_bomber.active = false;
      m_player_lives--;
      m_player.explode();
      sound_generator.tones.emplace_back(100, 110, 1000, 200, square_wave, 2);
      sound_generator.noises.emplace_back(1000, 4, 16, 500, 2);
      killed_jingle.play();
  }

  // Guardian hitting player
  if (guardian.active &&
      guardian.x >= m_player.x && guardian.x <= m_player.x + PLAYER_WIDTH &&
      guardian.y >= m_player.y && guardian.y <= m_player.y + PLAYER_HEIGHT) {
      guardian.active = false;
      if(m_player_lives < 3) m_player_lives++;
      sound_generator.tones.emplace_back(800, 2000, 2000, 1000, sin_wave, 2);
  }
}

void c_game :: draw()
{
  draw_stars();
  m_player.draw();
  asteroid.draw();
  guardian.draw();
  dive_bomber.draw();
  for (auto &b : m_enemies) b.draw();
  for (auto &b : m_player_bullets) b.draw();
  for (auto &b : m_enemy_bullets) b.draw();
  update_status();
}

void c_game :: update_status()
{
  //display score
  char buffer[20];
  snprintf(buffer, 20, "%05u LEVEL %2u", m_total_score, m_level);
  m_frame_buffer.draw_string(5, 5, font_16x12, buffer, colours[(m_level-1)%10]);
  
  //display lives
  for(uint8_t idx=0; idx<m_player_lives; ++idx)
  {
    m_frame_buffer.draw_image(m_width-((idx+1)*30), 5, 20, 30, (uint16_t*)player_sprite);
  }
}

void c_game :: set_difficulty()
{
  switch((m_level-1)%10)
  {
    case 0: 
      m_enemy_rate_of_fire = 60;
      m_asteroid_interval = 20*30;
      m_asteroid_speed = 2;
      m_dive_bomber_interval = 20*25;
      m_dive_bomber_speed = 2;
      break;
    case 1: 
      m_enemy_rate_of_fire = 50;
      m_asteroid_interval = 20*20;
      m_asteroid_speed = 3;
      m_dive_bomber_interval = 20*24;
      m_dive_bomber_speed = 3;
      break;
    case 2: 
      m_enemy_rate_of_fire = 40;
      m_asteroid_interval = 20*15;
      m_asteroid_speed = 4;
      m_dive_bomber_interval = 20*23;
      m_dive_bomber_speed = 4;
      break;
    case 3: 
      m_enemy_rate_of_fire = 30;
      m_asteroid_interval = 20*10;
      m_asteroid_speed = 5;
      m_dive_bomber_interval = 20*22;
      m_dive_bomber_speed = 5;
      break;
    case 4: 
      m_enemy_rate_of_fire = 20;
      m_asteroid_interval = 20*5;
      m_asteroid_speed = 6;
      m_dive_bomber_interval = 20*13;
      m_dive_bomber_speed = 5;
      break;
    case 5: 
      m_enemy_rate_of_fire = 10;
      m_asteroid_interval = 20*4;
      m_asteroid_speed = 7;
      m_dive_bomber_interval = 20*12;
      m_dive_bomber_speed = 6;
      break;
    case 6: 
      m_enemy_rate_of_fire = 5;
      m_asteroid_interval = 20*3;
      m_asteroid_speed = 8;
      m_dive_bomber_interval = 20*11;
      m_dive_bomber_speed = 7;
      break;
    case 7: 
      m_enemy_rate_of_fire = 3;
      m_asteroid_interval = 20*3;
      m_asteroid_speed = 9;
      m_dive_bomber_interval = 20*3;
      m_dive_bomber_speed = 8;
      break;
    case 8: 
      m_enemy_rate_of_fire = 3;
      m_asteroid_interval = 20*3;
      m_asteroid_speed = 10;
      m_dive_bomber_interval = 20*3;
      m_dive_bomber_speed = 8;
      break;
    case 9: 
      m_enemy_rate_of_fire = 3;
      m_asteroid_interval = 20*3;
      m_asteroid_speed = 11;
      m_dive_bomber_interval = 20*3;
      m_dive_bomber_speed = 9;
      break;
  }
}

void c_game :: next_level(c_track &next_jingle)
{
  
  if(m_tranche == 5) {
    m_level++;
    m_tranche = 1;
    set_difficulty();
    next_jingle.play();
  } else {
    m_tranche++;
  }

  for (auto &e: m_enemies) {
    e.alive = true;
  }

  int i = 0;
  for (int row = 0; row < m_num_rows; row++) {
    for (int col = 0; col < 8; col++) {
      m_enemies[i].x = col * 24 + 10;
      m_enemies[i].y = row * 20 + 40;
      i++;
    }
  }
  
}

bool c_game :: is_game_over()
{
  for (auto &e: m_enemies) {
    if(e.alive && e.y+ENEMY_HEIGHT >= m_height) {
      return true;
    }
  }
  if (m_player_lives <= 0) return true;
  return false;
}


void c_game :: game_over_screen()
{
  c_track backing(sound_generator, RetroGameTheme, sizeof(RetroGameTheme)/sizeof(note_t), square_wave, 3);
   c_track bass(sound_generator, RetroBass, sizeof(RetroBass)/sizeof(note_t), square_wave, 3);
  backing.repeat();
  //bass.repeat();
  while (!(m_fire_button.is_pressed() || m_fire_button.is_pressed()))
  {
    const uint16_t image_width = 150;
    const uint16_t image_height = 100;
    uint32_t t0 = millis();
    m_frame_buffer.clear(COLOUR_BLACK);
    update_stars();
    draw_stars();

    if (!m_scores.empty() && m_total_score > m_scores.front().score) {
      // newScore is higher than the current top score
      m_frame_buffer.draw_string(90, 6, font_16x12, "Top Score!!!", COLOUR_NAVY);
      m_frame_buffer.draw_string(88, 4, font_16x12, "Top Score!!!", COLOUR_BLUE);
    }

    else if (m_scores.size() < 10 || m_total_score > m_scores.back().score) {
      // newScore belongs in the top 10
      m_frame_buffer.draw_string(90, 6, font_16x12, "High Score!!", COLOUR_NAVY);
      m_frame_buffer.draw_string(88, 4, font_16x12, "High Score!!", COLOUR_BLUE);

    }


    m_frame_buffer.draw_image((m_width-image_width)/2, (m_height-image_height)/2, image_width, image_height, game_over);
    backing.run();
    bass.run();
    sound_generator.run();
    m_display->writeImage(0, 0, m_width, m_height, m_buffer);
    //erial.println(millis()-t0);
  }
}

void c_game :: high_score_screen()
{

  insert_high_score(m_players[m_player_idx], m_total_score, m_level);

  c_track backing(sound_generator, RetroGameTheme, sizeof(RetroGameTheme)/sizeof(note_t), square_wave, 3);
  c_track bass(sound_generator, RetroBass, sizeof(RetroBass)/sizeof(note_t), square_wave, 3);
  backing.repeat();
  //bass.repeat();
  while (!(m_fire_button.is_pressed() || m_fire_button.is_pressed()))
  {
    const uint16_t image_width = 150;
    const uint16_t image_height = 100;
    m_frame_buffer.clear(COLOUR_BLACK);
    update_stars();
    draw_stars();
    m_frame_buffer.draw_string(94, 0, font_16x12, "High Scores", COLOUR_CYAN);

    uint16_t x = 30;
    uint8_t idx=0;
    for (const auto &entry : m_scores) {
      char buffer[27];
      snprintf(buffer, 27, "%-10s %5u level %2u\n", entry.name, entry.score, entry.level);
      m_frame_buffer.draw_string(8, x, font_16x12, buffer, colours[idx]);
      x+=20;
      idx++;
    }

    backing.run();
    //bass.run();
    sound_generator.run();
    m_display->writeImage(0, 0, m_width, m_height, m_buffer);
  }
}

void c_game :: splash_screen()
{
  c_track backing(sound_generator, RetroGameTheme, sizeof(RetroGameTheme)/sizeof(note_t), square_wave, 3);
  c_track bass(sound_generator, RetroBass, sizeof(RetroBass)/sizeof(note_t), square_wave, 3);
  backing.repeat();
  //bass.repeat();
  while (!(m_fire_button.is_pressed() || m_fire_button.is_pressed()))
  {
    const uint16_t image_width = 320;
    const uint16_t image_height = 72;
    m_frame_buffer.clear(COLOUR_BLACK);
    update_stars();
    draw_stars();
    m_frame_buffer.draw_string(5, m_height-15, font_8x5, "Copyright (C) Jonathan Dawson 2025", COLOUR_WHITE, 128);
    m_frame_buffer.draw_string(5, m_height-25, font_8x5, "101things.readthedocs.io", COLOUR_WHITE, 128);
    m_frame_buffer.draw_image((m_width-image_width)/2, (m_height-image_height)/2, image_width, image_height, splash);
    backing.run();
    //bass.run();
    sound_generator.run();
    m_display->writeImage(0, 0, m_width, m_height, m_buffer);
  }
}

void c_game :: splash_screen2()
{
  c_track backing(sound_generator, RetroGameTheme, sizeof(RetroGameTheme)/sizeof(note_t), square_wave, 3);
  c_track bass(sound_generator, RetroBass, sizeof(RetroBass)/sizeof(note_t), square_wave, 3);
  backing.repeat();
  //bass.repeat();
  uint8_t frame = 0;
  while (!(m_fire_button.is_pressed() || m_fire_button.is_pressed()))
  {
    const uint16_t image_width = 320;
    const uint16_t image_height = 72;
    m_frame_buffer.clear(COLOUR_BLACK);
    update_stars();
    draw_stars();

    uint16_t x = 20;
    uint16_t step = 35;
    m_frame_buffer.draw_image(m_width/4, x, 16, 12, frame&0x8?(uint16_t*)spawn:(uint16_t*)spawn1);
    m_frame_buffer.draw_string(m_width/2, x, font_16x12, "= 50", colours[0]);
    x+=step;
    m_frame_buffer.draw_image(m_width/4, x, 16, 12, frame&0x8?(uint16_t*)alien1:(uint16_t*)alien2);
    m_frame_buffer.draw_string(m_width/2, x, font_16x12, "= 30", colours[1]);
    x+=step;
    m_frame_buffer.draw_image(m_width/4, x, 16, 12, frame&0x8?(uint16_t*)alien3:(uint16_t*)alien4);
    m_frame_buffer.draw_string(m_width/2, x, font_16x12, "= 20", colours[2]);
    x+=step;
    m_frame_buffer.draw_image(m_width/4, x, 16, 12, frame&0x8?(uint16_t*)alien5:(uint16_t*)alien6);
    m_frame_buffer.draw_string(m_width/2, x, font_16x12, "= 10", colours[3]);
    x+=step;
    m_frame_buffer.draw_image(m_width/4, x, 16, 16, frame&0x8?(uint16_t*)fireball:(uint16_t*)fireball1);
    m_frame_buffer.draw_string(m_width/2, x, font_16x12, "= ??", colours[4]);
    x+=step;
    m_frame_buffer.draw_image(m_width/4, x, 16, 16, frame&0x8?(uint16_t*)guardian1:(uint16_t*)guardian2);
    m_frame_buffer.draw_string(m_width/2, x, font_16x12, "= ??", colours[5]);
    frame++;

    backing.run();
    //bass.run();
    sound_generator.run();
    m_display->writeImage(0, 0, m_width, m_height, m_buffer);
  }
}

void c_game :: pause()
{
  const uint16_t text_width = 6 * 12;
  const uint16_t text_height = 12;
  const uint16_t box_width = text_width + 20;
  const uint16_t box_height = 20;
  m_frame_buffer.fill_rect((m_width - box_width)/2, (m_height-box_height)/2, box_width, box_height, COLOUR_YELLOW, 64);
  m_frame_buffer.draw_string((m_width - text_width)/2, (m_height-text_height)/2, font_16x12, "PAUSED", COLOUR_PURPLE);
  m_display->writeImage(0, 0, m_width, m_height, m_buffer);
  while (!m_pause_button.is_pressed())
  {

  }
}

c_game :: c_game(c_frame_buffer &frame_buffer, ILI934X *display, uint16_t * buffer, uint16_t width, uint16_t height, uint32_t cpu_freq) :
m_width(width),
m_height(height),
m_frame_buffer(frame_buffer),
sound_generator(cpu_freq),
m_player(*this),
m_fire_button(17),
m_pause_button(20),
m_right_button(21),
m_left_button(22),
asteroid(*this),
guardian(*this),
dive_bomber(*this),
m_scores(10),
m_player_idx(0),
m_players{0}
{
  m_display = display;
  m_buffer = buffer;
  strncpy(m_players[0], "PLAYER 1", 10);
  strncpy(m_players[1], "PLAYER 1", 10);
  strncpy(m_players[2], "PLAYER 1", 10);
  strncpy(m_players[3], "PLAYER 1", 10);
  strncpy(m_players[4], "PLAYER 1", 10);
  strncpy(m_players[5], "PLAYER 1", 10);
  strncpy(m_players[6], "PLAYER 1", 10);
  strncpy(m_players[7], "PLAYER 1", 10);
  strncpy(m_players[8], "PLAYER 1", 10);
  strncpy(m_players[9], "PLAYER 1", 10);
}


 // Write vector to EEPROM
void c_game::save_scores() {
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
void c_game::load_scores() {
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

void c_game::choose_player()
{
  const uint8_t num_items_on_screen = 9;
  uint8_t offset = 0;

  c_track backing(sound_generator, RetroGameTheme, sizeof(RetroGameTheme)/sizeof(note_t), square_wave, 3);
  c_track bass(sound_generator, RetroBass, sizeof(RetroBass)/sizeof(note_t), square_wave, 3);
  backing.repeat();

  while (1)
  {
    m_frame_buffer.clear(COLOUR_BLACK);
    update_stars();
    draw_stars();
    
    if(m_left_button.is_pressed() && m_player_idx > 0) m_player_idx--;
    if(m_right_button.is_pressed() && m_player_idx < m_num_players-1) m_player_idx++;
    
    //ok
    if(m_fire_button.is_pressed()) return;

    //edit
    if(m_pause_button.is_pressed()) text_entry(m_players[m_player_idx], m_num_players);
    
    if(m_player_idx < offset) offset--;
    if(m_player_idx > offset+num_items_on_screen-1) offset++;

    for(uint8_t idx=0; idx < num_items_on_screen; ++idx)
    {
      const uint8_t player_item_index = idx + offset;
      
      if(player_item_index < m_num_players)
      {
        uint16_t text_width = strlen(m_players[player_item_index])*12;
        m_frame_buffer.draw_string((m_width-text_width)/2, 32 + ((idx)*20), font_16x12, m_players[player_item_index], colours[player_item_index], 256);
        if(m_player_idx == player_item_index) m_frame_buffer.draw_rect((m_width-text_width)/2-1, 30 + ((idx)*20), text_width+2, 17, colours[player_item_index]);
      } 
    }

    backing.run();
    //bass.run();
    sound_generator.run();
    m_display->writeImage(0, 0, m_width, m_height, m_buffer);

  }
}

static char char_select[4][4][4] = {

{
{'A', 'B', 'C', 'D'},
{'E', 'F', 'G', 'H'},
{' ', ' ', ' ', '_'},
{'<', '>', '#', '!'},
},

{
{'I', 'J', 'K', 'L'},
{'M', 'N', 'O', 'P'},
{'Q', ' ', ' ', '_'},
{'<', '>', '#', '!'},
},

{
{'R', 'S', 'T', 'U'},
{'V', 'W', 'X', 'Y'},
{'Z', ' ', ' ', '_'},
{'<', '>', '#', '!'},
},

{
{'0', '1', '2', '3'},
{'4', '5', '6', '7'},
{'8', '9', ' ', '_'},
{'<', '>', '#', '!'},
}

};

static uint8_t get_char0(c_button *buttons[], ILI934X *display)
{
  display->fillRect(0, 120, 120, 320, COLOUR_BLACK);
  for(uint8_t i=0; i<4; i++)
  {
    for(uint8_t j=0; j<4; j++)
    {
      char disp[20];
      snprintf(disp, 20, " %c%c%c%c", char_select[i][j][0], char_select[i][j][1],char_select[i][j][2],char_select[i][j][3]);
      display->drawString(10+i*75, 120+j*20, font_16x12, disp, COLOUR_WHITE, COLOUR_BLACK);
    }
  }

  while(1)
  {
    for(uint8_t i=0; i<4; i++)
    {
      if(buttons[i]->is_pressed()) return i; 
    }
  }

}

static uint8_t get_char1(c_button *buttons[], ILI934X *display, uint8_t sel1)
{
  display->fillRect(0, 120, 120, 320, COLOUR_BLACK);
  for(uint8_t i=0; i<4; i++)
  {
      char disp[20];
      snprintf(disp, 20, " %c%c%c%c", char_select[sel1][i][0], char_select[sel1][i][1],char_select[sel1][i][2],char_select[sel1][i][3]);
      display->drawString(10+i*75, 120, font_16x12, disp, COLOUR_WHITE, COLOUR_BLACK);
  }

  while(1)
  {
    for(uint8_t i=0; i<4; i++)
    {
      if(buttons[i]->is_pressed()) return i; 
    }
  }

}

static uint8_t get_char2(c_button *buttons[], ILI934X *display, uint8_t sel0, uint8_t sel1)
{
  display->fillRect(0, 120, 120, 320, COLOUR_BLACK);
  if(sel1==3){
    display->drawString(16, 120, font_16x12, " LEFT RIGHT ENTER CLEAR", COLOUR_WHITE, COLOUR_BLACK);
  } else {
    for(uint8_t i=0; i<4; i++)
    {
      char disp[20];
      snprintf(disp, 20, "%c", char_select[sel0][sel1][i]);
      display->drawString(10+i*75, 120, font_16x12, disp, COLOUR_WHITE, COLOUR_BLACK);
    }
  }

  while(1)
  {
    for(uint8_t i=0; i<4; i++)
    {
      if(buttons[i]->is_pressed()) return i; 
    }
  }

}


void c_game::text_entry(char string[], uint8_t n)
{
  c_button* buttons[] = {&m_left_button, &m_right_button, &m_pause_button, &m_fire_button};
  uint8_t cursor = 0;
  while(1)
  {
    m_display->clear();
    m_display->drawRect((m_width-(n*12))/2, 20, 16, n*12, COLOUR_NAVY);
    m_display->drawString((m_width-(n*12))/2, 20, font_16x12, string, COLOUR_WHITE, COLOUR_NAVY);
    m_display->drawRect((m_width-(n*12))/2 + cursor*12, 20, 16, 12, COLOUR_RED);

    uint8_t sel0 = get_char0(buttons, m_display);
    uint8_t sel1 = get_char1(buttons, m_display, sel0);
    uint8_t sel2 = get_char2(buttons, m_display, sel0, sel1);

    char entry = char_select[sel0][sel1][sel2];

    if(entry == '<'){
      cursor--;
    } else if (entry == '>'){
      cursor++;
    } else if (entry == '#'){
      save_scores();
      return;
    } else if (entry == '!'){
      for(uint8_t i=0; i<n; i++) string[i] = 0;
      cursor=0;
    } else if (entry == '_'){
      string[cursor++] = ' ';
    } else {
      string[cursor++] = entry;
    }

    if(cursor == n) return;
    cursor %= n;
  }
}