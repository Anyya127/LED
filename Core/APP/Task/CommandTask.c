#include "LEDType.h"
#include "cmsis_os.h"
#include "cmsis_os2.h"
#include "command.h"
#include "main.h"
#include "oled.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_uart.h"
#include "usart.h"
#include <stdint.h>
#include <stdlib.h>
#include <sys/_intsup.h>

void StartCommandTask(void *argument) {

  uint8_t *received_command;

  uint8_t command_length;

  LEDMessage led_io;
  IIC *iic = (IIC *)malloc(sizeof(IIC));

  uint8_t ledColor = 0;
  uint8_t ledState = 0;

  for (;;) {

    osMessageQueueGet(CommandQueueHandle, &received_command, NULL,
                      osWaitForever);
    uint8_t command[50];
    memcpy(command, received_command, 50);
    free(received_command);
    if (command[0] == 0xaa) {
      command_length = command[1];

      for (uint8_t n = 2; n <= command_length - 2; n = n + 2) {

        HAL_UART_Transmit(&huart2, &command[n], 1, 10);
        HAL_UART_Transmit(&huart2, &command[n + 1], 1, 10);

        switch (command[n]) {
        case 0x01:
          ledColor = Red;
          led_io.GPIO = GPIOA;
          led_io.Pin = GPIO_PIN_8;
          break;
        case 0x02:
          ledColor = Green;
          led_io.GPIO = GPIOA;
          led_io.Pin = GPIO_PIN_9;
          break;
        case 0x03:
          ledColor = Yellow;
          led_io.GPIO = GPIOA;
          led_io.Pin = GPIO_PIN_10;
          break;
        }
        switch (command[n + 1]) {
        case 0x01:
          led_io.state = On;
          ledState = 1;
          break;
        case 0x0f:
          led_io.state = Off;
          ledState = 0;
          break;
        }

        switch (ledColor) {
        case Red: {
          if (ledState) {
            iic->red = On;
          } else {
            iic->red = Off;
          }
          break;
        }
        case Green: {
          if (ledState) {
            iic->green = On;
          } else {
            iic->green = Off;
          }
          break;
        }
        case Yellow: {
          if (ledState) {
            iic->yellow = On;
          } else {
            iic->yellow = Off;
          }
          break;
        }
        }
        HAL_GPIO_WritePin(led_io.GPIO, led_io.Pin, led_io.state);
      }

      OLED_NewFrame();

      OLED_PrintASCIIString(0, 0, "LED Status", &afont16x8, OLED_COLOR_NORMAL);

      OLED_PrintASCIIString(9, 20, "Red:", &afont12x6, OLED_COLOR_NORMAL);
      OLED_PrintASCIIString(9, 37, "Green:", &afont12x6, OLED_COLOR_NORMAL);
      OLED_PrintASCIIString(9, 54, "Yellow:", &afont12x6, OLED_COLOR_NORMAL);

      if (iic->red == On) {
        OLED_PrintASCIIString(34, 20, "On", &afont12x6, OLED_COLOR_NORMAL);
      } else {
        OLED_PrintASCIIString(34, 20, "Off", &afont12x6, OLED_COLOR_NORMAL);
      }
      if (iic->green == On) {
        OLED_PrintASCIIString(46, 37, "On", &afont12x6, OLED_COLOR_NORMAL);
      } else {
        OLED_PrintASCIIString(46, 37, "Off", &afont12x6, OLED_COLOR_NORMAL);
      }
      if (iic->yellow == On) {
        OLED_PrintASCIIString(52, 54, "On", &afont12x6, OLED_COLOR_NORMAL);
      } else {
        OLED_PrintASCIIString(52, 54, "Off", &afont12x6, OLED_COLOR_NORMAL);
      }

      OLED_ShowFrame();
    }
  }
  free(iic);
}
