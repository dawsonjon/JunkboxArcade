#include <SDL.h>
#include <cstdint>
#include <ctime>
#include "../Pico-Games/frame_buffer.h"
#include "../Pico-Games/terrorform.h"
#include "../Pico-Games/button.h"

uint16_t buffer_image[320][240];
uint16_t buffer_image_byte_swapped[320][240];
c_frame_buffer frame_buffer(static_cast<uint16_t*>(buffer_image[0]), 320, 240);

button button_up(17);
button button_down(20);
button button_right(21);
button button_left(22);

s_terror_settings terror_settings = {

  {
    {"unknown", 64000},
    {"unknown", 32000},
    {"unknown", 16000},
    {"unknown", 8000},
    {"unknown", 4000},
    {"unknown", 2000},
    {"unknown", 1000},
    {"unknown", 100},
    {"unknown", 10},
    {"unknown", 1},
  }

};
c_terror_form terror_form;


SDL_Window* window;
SDL_Renderer* renderer;
SDL_Texture* texture;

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


   terror_form.play("Player 1", terror_settings);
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
