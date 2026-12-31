#include "pico/stdlib.h"
#include "log.h"
#include "led.h"
#include "button.h"

int main(void)
{
  stdio_init_all();
  LOG("sec-key: boot\n");
  led_init();
  button_init();
  led_set_pattern(LED_IDLE);
  int presses = 0;
  while (true)
  {
    button_update();
    led_update();
    if (button_take_press())
    {
      presses++;
      LOG("press %d\n", presses);
      led_set_pattern(LED_WINK);
    }
  }
}
