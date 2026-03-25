/*
 * lcd_gpio.h
 *
 *  Created on: 25 thg 12, 2024
 *      Author: NhatTV
 */

#ifndef __LCD_GPIO_H
#define __LCD_GPIO_H
#include "u8g2.h"

#define OFF_BACKLIGHT               0
#define ON_BACKLIGHT                1

void initLedBacklight(void * pData);
void onBacklight(void * pData);
void offBacklight(void * pData);
void resetLCD(void);
uint8_t u8g2_gpio_and_delay_gd32(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);

#endif
