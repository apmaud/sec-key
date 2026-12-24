// custom logger that can be turned off
#pragma once
#include <stdio.h>
#ifdef SECKEY_LOG
#define LOG(...) printf(__VA_ARGS__)
#else
#define LOG(...) \
  do { \
  } while (0)
#endif
