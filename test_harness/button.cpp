#include "../Pico-Games/button.h"

#include <SDL.h>
#include <ctime>

extern bool btn_up;
extern bool btn_down;
extern bool btn_left;
extern bool btn_right;
extern bool touch_pressed;
extern int touch_x;
extern int touch_y;
extern void event_update();

button ::button(uint8_t gpio_num) : gpio_num(gpio_num)
{
}

void button ::update_state()
{

  event_update();
  bool active = (btn_up && gpio_num == 17 ||
    btn_down && gpio_num == 20 ||
    btn_right && gpio_num == 21 ||
    btn_left && gpio_num == 22);


  if (button_state == up) {
    if (active) // on
    {
      time_pressed = clock();
      button_state = down;
    }
  } else if (button_state == down) {
    if ((clock() - time_pressed) > CLOCKS_PER_SEC/2) {
      button_state = held;
    } else if (!active) // off
    {
      if ((clock() - time_pressed) > (CLOCKS_PER_SEC/400)) {
        button_state = pressed;
      } else {
        button_state = up;
      }
    }
  } else if (button_state == pressed) {
    button_state = up;
  } else if (button_state == held) {
    if (!active) // off
    {
      button_state = up;
    }
  }

}

bool button ::is_pressed()
{
  update_state();
  return button_state == pressed;
}

bool button ::is_held()
{
  update_state();
  return button_state == held;
}
