#include <SDL.h>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include "../Pico-Games/frame_buffer.h"
#include "../Pico-Games/games.h"
#include "../Pico-Games/button.h"

uint16_t buffer_image[320][240];
uint16_t buffer_image_byte_swapped[320][240];
c_frame_buffer frame_buffer(static_cast<uint16_t*>(buffer_image[0]), 320, 240);

s_game_settings settings = {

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
    {"PlayerX", 64000},
    {"PlayerX", 32000},
    {"PlayerX", 16000},
    {"PlayerX", 8000},
    {"PlayerX", 4000},
    {"PlayerX", 2000},
    {"PlayerX", 1000},
    {"PlayerX", 100},
    {"PlayerX", 10},
    {"PlayerX", 1},
  }},

  // snake settings
  {{
    {"PlayerX", 64000},
    {"PlayerX", 32000},
    {"PlayerX", 16000},
    {"PlayerX", 8000},
    {"PlayerX", 4000},
    {"PlayerX", 2000},
    {"PlayerX", 1000},
    {"PlayerX", 100},
    {"PlayerX", 10},
    {"PlayerX", 1},
  }},

  // terrorform settings
  {{
    {"PlayerX", 64000},
    {"PlayerX", 32000},
    {"PlayerX", 16000},
    {"PlayerX", 8000},
    {"PlayerX", 4000},
    {"PlayerX", 2000},
    {"PlayerX", 1000},
    {"PlayerX", 100},
    {"PlayerX", 10},
    {"PlayerX", 1},
  }},

  //Invaderoids settings
  {{
    {"PlayerX", 64000, 10},
    {"PlayerX", 32000, 9},
    {"PlayerX", 16000, 8},
    {"PlayerX", 8000, 7},
    {"PlayerX", 4000, 6},
    {"PlayerX", 2000, 5},
    {"PlayerX", 1000, 4},
    {"PlayerX", 100, 3},
    {"PlayerX", 10, 2},
    {"PlayerX", 1, 1},
  }}

};

button button_up(17);
button button_down(20);
button button_right(21);
button button_left(22);

SDL_Window* window;
SDL_Renderer* renderer;
SDL_Texture* texture;
uint32_t seed = 1234555;

int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "Pico Emulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        320 * 2,
        240 * 2,
        0
    );

    renderer = SDL_CreateRenderer(window, -1, 0);

    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGB565,
        SDL_TEXTUREACCESS_STREAMING,
        320,
        240
    );


  while(1) play_games(settings);
}

uint32_t get_millis()
{
  return clock()*1000/CLOCKS_PER_SEC;
}

void write_image()
{
    for(int i=0; i<320; i++){
      for(int j=0; j<240; j++){
        uint16_t bytes = buffer_image[i][j];
        bytes = bytes << 8 | bytes >> 8;
        buffer_image_byte_swapped[i][j] = bytes;
      }
    }


    SDL_UpdateTexture(
        texture,
        nullptr,
        buffer_image_byte_swapped,
        320 * sizeof(uint16_t)
    );

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);

    uint32_t static last_time = clock();

    while(clock() - last_time < CLOCKS_PER_SEC/20){}
    last_time = clock();

}
bool btn_up    = false;
bool btn_down  = false;
bool btn_left  = false;
bool btn_right = false;
bool touch_pressed = false;
int touch_x = false;
int touch_y = false;

void event_update() {

  SDL_Event event;
  SDL_PollEvent(&event);

  //check keyboard
  const Uint8* keys = SDL_GetKeyboardState(NULL);
  btn_up    = keys[SDL_SCANCODE_UP];
  btn_down  = keys[SDL_SCANCODE_DOWN];
  btn_left  = keys[SDL_SCANCODE_LEFT];
  btn_right = keys[SDL_SCANCODE_RIGHT];

  //check buttons
  int mx, my;
  Uint32 buttons = SDL_GetMouseState(&mx, &my);
  touch_pressed = buttons & SDL_BUTTON(SDL_BUTTON_LEFT);
  if(touch_pressed){
    touch_x = mx/2;
    touch_y = my/2;
  }

  //check quit
  if (event.type == SDL_QUIT){
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    exit(0);
  }

}

bool is_touched(){
  event_update();
  return touch_pressed;
}
void get_point(int16_t &x, int16_t &y){
  x = touch_x;
  y = touch_y;
}
