#include "pico/stdlib.h"
#include "rp2350-one.h"
#include "button.h"

static bool last_raw; // what pin said last time
static uint64_t last_change_us; // when it last changed, microseconds
static bool pressed; // is button down
static bool press_event; // is there an event

void button_init(void)
{
  gpio_init(SK_BUTTON_PIN);
  gpio_set_dir(SK_BUTTON_PIN, GPIO_IN); //listen
  gpio_pull_up(SK_BUTTON_PIN); // makes the pin sit at 3.3V, resistor in chip switched on
}

// button bounce handling
void button_update(void)
{
  bool raw = !gpio_get(SK_BUTTON_PIN); // capture current state of pin
  uint64_t now = time_us_64();
  if (raw != last_raw) // if current state is different than last capture
  {
    last_raw = raw;
    last_change_us = now;
  }
  // if current state is not what we believe(pressed) and it has been more than 20ms
  else if (raw != pressed && now - last_change_us >= 20000)
  {
    pressed = raw;
    if (pressed)
    {
      press_event = true;
    }
  }
}

// handover of press, new press event for every req
bool button_take_press(void)
{
  bool e = press_event;
  press_event = false;
  return e;
}

