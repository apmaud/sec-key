#include "pico/stdlib.h"
#include "log.h"

int main(void)
{
  stdio_init_all();
  while (true)
  {
    LOG("sec-key: alive\n");
    sleep_ms(1000);
  }
}
