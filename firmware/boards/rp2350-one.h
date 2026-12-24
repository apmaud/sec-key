// Where pin and bus settings are set for the RP2350-One board
#pragma once
#define SK_I2C i2c1 // RP2350 has two I2C unites, GP26 and GP27 belong to this one
#define SK_I2C_SDA_PIN 26 // data wire to secure element
#define SK_I2C_SCL_PIN 27 // clock wire to secure element
#define SK_I2C_BAUD (100 * 1000) // how fast the bus runs, 100k bps
#define SK_BUTTON_PIN 15
#define SK_LED_PIN 16
#define SK_ATECC_ADDR7 0x60 // secure element addr on bus
