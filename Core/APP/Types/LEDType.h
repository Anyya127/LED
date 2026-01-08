#ifndef LED_LEDType_h
#define LED_LEDType_h

#include "stm32f103xb.h"
#include <stdint.h>

typedef enum {
  Off = 0,
  On = 1,
} LEDState;

typedef enum {
  Red = 1,
  Green = 2,
  Yellow = 3,
} LEDColor;

typedef struct {
  uint8_t red;
  uint8_t green;
  uint8_t yellow;
} IIC;

typedef struct {
  GPIO_TypeDef *GPIO;
  uint16_t Pin;
  LEDState state;
} LEDMessage;

#endif