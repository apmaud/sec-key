#include "pico/stdlib.h"
#include "log.h"
#include "led.h"

int main(void)
{
  stdio_init_all();
  LOG("sec-key: boot\n");
  led_init();
  led_set_pattern(LED_IDLE);
  while (true)
  {
    led_update();
  }
}
