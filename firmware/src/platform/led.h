// LED interface
#pragma once

// LED_OFF - stays dark
// LED_IDLE - slow green blink - On and nothing to do
// LED_TOUCH_ME - fast amber blink - press the button
// LED_WINK - fast blue flicker for 1s - here i am
// LED_ERROR - steady red - something went wrong
typedef enum { LED_OFF, LED_IDLE, LED_TOUCH_ME, LED_WINK, LED_ERROR } led_pattern;

void led_init(void);
void led_set_pattern(led_pattern p);
void led_update(void);
