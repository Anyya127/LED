#include "KeyType.h"
#include "LEDType.h"
#include "cmsis_os.h"
#include "cmsis_os2.h"
#include "main.h"
#include "usart.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define KEY_DEBOUNCE_COUNT 254

KeyIO key = {
    .port = GPIOB,
    .pin = 12,
};

#define IS_KEY_PRESSED() (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == 0)
uint8_t isKeyClickrd(void) {

  static uint8_t count = 0;
  static uint8_t pressed = 0;
  if ((IS_KEY_PRESSED()) && (!pressed)) {
    count++;
    if (count > KEY_DEBOUNCE_COUNT) {
      pressed = 1;
      return 1;
    }
  } else if (!(IS_KEY_PRESSED())) {
    pressed = 0;
    count = 0;
  }
  return 0;
}

void StartKeyTask(void *argument) {
  uint8_t num = 0;

  for (;;) {
    if (isKeyClickrd()) {
      num++;

      num = num % 5;
      uint8_t command0[] = {0xaa, 0x0a, 0x01, 0x0f, 0x02,
                            0x0f, 0x03, 0x0f, 0x01, 0x01};

      uint8_t command1[] = {0xaa, 0x0a, 0x01, 0x0f, 0x02,
                            0x0f, 0x03, 0x0f, 0x02, 0x01};

      uint8_t command2[] = {0xaa, 0x0a, 0x01, 0x0f, 0x02,
                            0x0f, 0x03, 0x0f, 0x03, 0x01};

      uint8_t command3[] = {0xaa, 0x08, 0x01, 0x01, 0x02, 0x01, 0x03, 0x01};
      uint8_t command4[] = {0xaa, 0x08, 0x01, 0x0f, 0x02, 0x0f, 0x03, 0x0f};

      uint8_t *send = NULL;

      switch (num) {
      case 0: {
        send = malloc(sizeof(command0));
        memcpy(send, command0, sizeof(command0));

        break;
      }
      case 1: {
        send = malloc(sizeof(command1));
        memcpy(send, command1, sizeof(command1));

        break;
      }
      case 2: {
        send = malloc(sizeof(command2));
        memcpy(send, command2, sizeof(command2));

        break;
      }
      case 3: {
        send = malloc(sizeof(command3));
        memcpy(send, command3, sizeof(command3));

        break;
      }
      case 4: {
        send = malloc(sizeof(command4));
        memcpy(send, command4, sizeof(command4));

        break;
      }
      }
      osDelay(10);
      if (send != NULL)
        osMessageQueuePut(CommandQueueHandle, &send, 0, 10);
    }
  }
}
