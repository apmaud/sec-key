// Stack canary, compiler puts this behind every local array and checks before fn returns
#include <stdint.h>
#include "pico.h"
#include "pico/rand.h"

uintptr_t __stack_chk_guard = 0x5EC4E75Au; // canary value
void __stack_chk_fail(void);

__attribute__((constructor, optimize("no-stack-protector"))) static void choose_guard(void)
{
  __stack_chk_guard = get_rand_32();
}

__attribute__((noreturn)) void __stack_chk_fail(void) // canary is dead, called 
{
  panic("stack damaged");
}


