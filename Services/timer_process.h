/*
 * timer_process.h
 *
 *  Created on: 26 thg 11, 2024
 *      Author: NhatTV
 */

#ifndef __TIMER_PROCESS_H
#define __TIMER_PROCESS_H

#include <stdint.h>
#include <stdbool.h>

void Process_Timer_Events(void);
void start_timer(uint32_t millis, void(*callback)(void* data), void* ptr);
void cancel_timer(void(*callback)(void* data));
bool is_timer_running(void(*callback)(void* data));
uint32_t get_tick_count(void);
void delay_ms(uint32_t ms);
void rebootDevice(void * pData);
#endif
