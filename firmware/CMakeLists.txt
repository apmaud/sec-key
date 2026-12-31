cmake_minimum_required(VERSION 3.13)
set(PICO_BOARD waveshare_rp2350_one) # grab gen info from SDK about the board
include(pico_sdk_import.cmake) # grabs file copied from SDK, finds SDK path
project(seckey C CXX ASM)
set(CMAKE_C_STANDARD 11)
pico_sdk_init() # Starts SDK

function(seckey_program name)
  target_include_directories(${name} PRIVATE src src/platform boards config) # where compiler looks for files in an #include
  target_sources(${name} PRIVATE src/platform/guard.c) # add one stack guard .c file to every seckey_program
  target_compile_options(${name} PRIVATE -Wall -Wextra -fstack-protector-strong)
  target_compile_definitions(${name} PRIVATE SECKEY_LOG=1 PICO_STACK_SIZE=0x1000 PICO_USE_STACK_GUARDS=1) # 
  target_link_libraries(${name} PRIVATE pico_stdlib pico_rand) 
  pico_enable_stdio_uart(${name} 1) # printf will go to serial pins UART rather than USB
  pico_enable_stdio_usb(${name} 0)
  pico_add_extra_outputs(${name})
endfunction()

add_executable(seckey src/main.c)

seckey_program(seckey)
  
# --- LED ---
pico_generate_pio_header(seckey ${CMAKE_CURRENT_LIST_DIR}/src/platform/ws2812.pio)
target_sources(seckey PRIVATE src/platform/led.c)
target_link_libraries(seckey PRIVATE hardware_pio)

# --- BUTTON ---
target_sources(seckey PRIVATE src/platform/button.c)
