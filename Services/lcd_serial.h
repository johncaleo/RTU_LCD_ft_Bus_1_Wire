/*
 * lcd_handle.h
 *
 *  Created on: 21 thg 12, 2024
 *      Author: NhatTV
 */

#ifndef __LCD_HANDLE_H
#define __LCD_HANDLE_H

#include <stdint.h>
#include <stdbool.h>
#include "lcd_display.h"

#define NUMBER_CHANNEL								9
#define NUMBER_REG_CHANNEL						14
#define NUMBER_REG_MBA								3
#define NUMBER_REG_MCCB								3

#define NUMBER_CHANNEL_SENSOR					9
#define NUMBER_SENSOR_ONE_CHANNEL			6
#define OFFSET_REG_SENSOR_CHANNEL			8

#define TIMEOUT_URT                   5 // ms

void initLCD(void * pData);
void LCD_RX_URT(uint8_t nData);
uint32_t readRegChannel(uint8_t nChannel, uint32_t nIndexReg);
uint32_t readRegMBA(uint32_t nIndexReg);
uint32_t readRegMCCB(uint32_t nIndexReg);
uint32_t readRegSensor(uint8_t nChannel, uint32_t nIndexReg);
bool hasDataSelection(uint8_t nIndex);
bool hasDataSensorChannel(uint8_t nChannel);
void resetRegisterLCD(void);
#endif
