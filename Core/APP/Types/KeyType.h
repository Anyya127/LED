#ifndef Key_KeyType_h
#define Key_KeyType_h

#include "stm32f103xb.h"
typedef struct {
  GPIO_TypeDef *port;
  uint16_t pin;
} KeyIO;

#endif
