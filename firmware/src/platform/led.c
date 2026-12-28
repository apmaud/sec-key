#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "ws2812.pio.h"
#include "rp2350-one.h"
#include "led.h"

// any of 3 PIO blocks and any of 4 small processors inside of them (state machine) given
static PIO pio;
static uint sm;

// pattern wanted now
static led_pattern pattern = LED_OFF;

// until when blue flicker goes on
static uint64_t wink_until_ms;
// colour the LED shows now
static uint32_t shown = 0xFFFFFFFF;

// three bytes into one number
static uint32_t colour(uint8_t r, uint8_t g, uint8_t b)
{
  return (uint32_t)r << 16 | (uint32_t)g << 8 | b;
}


// get hardware ready
void led_init(void)
{
  // where in PIO memory the program lands
  uint offset;
  // ask SDK for free state machine, load program into into
  bool ok = pio_claim_free_sm_and_add_program_for_gpio_range(&ws2812_program, &pio, &sm, &offset, SK_LED_PIN, 1, true);
  hard_assert(ok);

  // starts at this pin 800k bps, false for tricolour LED
  ws2812_program_init(pio, sm, offset, SK_LED_PIN, 800000, false);
}


//  
void led_set_pattern(led_pattern p)
{
  if (p == LED_WINK)
  {
    wink_until_ms = time_us_64() / 1000 + 1000; // add 1 second to current time
  }
  else
  {
    pattern = p;
  }
}

// What colour should the LED be now, and change if necessary
void led_update(void)
{

  // what time is it
  uint64_t now = time_us_64() / 1000; // how many ms stick has been on
  uint32_t want = 0; // colour that will be decided on, starts at 0 (dark)

  // flippers, on and off every time increment
  bool fast = (now / 125) % 2;
  bool slow = (now / 1000) % 2;

  // what colour should it be
  // if fast is true, this color, otherwise dark
  if (now < wink_until_ms)
  {
    want = fast ? colour(0,0,32) : 0; 
  }
  else if(pattern == LED_IDLE)
  {
    want = slow ? colour(0,8,0) : 0;
  }
  else if(pattern == LED_TOUCH_ME)
  {
    want = fast ? colour(24,16,0) : 0;
  }
  else if (pattern == LED_ERROR)
  {
    want = colour(32,0,0);
  }

  // is light already this colour?
  if (want != shown) // shown remembers the last colour sent
  {
    // if different send new colour to state machine to remember
    pio_sm_put_blocking(pio, sm, want << 8);
    shown = want;
  }
}
