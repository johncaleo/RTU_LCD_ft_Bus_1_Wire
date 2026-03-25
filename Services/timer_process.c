/*
 * timer_process.c
 *
 *  Created on: 26 thg 11, 2024
 *      Author: NhatTV
 */

#include "stddef.h"
#include "stdbool.h"
#include "timer_process.h"
#include "MG32x02z_Common_MID.h"

#define MAX_TIMER_COUNT             16
#define TIMER_EXPIRED(timer) ((uint32_t)(get_tick_count() - timer.start) >= timer.time)

typedef struct timer_t {
  uint32_t start;
  uint32_t time;
  void(*callback)(void* param);
  void* param;
} timer_t;

static timer_t timers[MAX_TIMER_COUNT] = { 0 };

/******************************** TIMER PROCESS EVENT *************************************/

void Process_Timer_Events(void) {

		int index;
		static void* param = NULL;
		static void(*callback)(void* param) = NULL;

		for (index = 0; index < MAX_TIMER_COUNT; index++)
		{
				if ((timers[index].callback != NULL) && TIMER_EXPIRED(timers[index]))
				{
						callback = timers[index].callback;
						param = timers[index].param;
						timers[index].callback = NULL;
						callback(param);
				}
		}
}

void start_timer(uint32_t millis, void(*callback)(void* data), void* ptr) {
  int index;
  for (index = 0; index < MAX_TIMER_COUNT; index++)
  {
    if ((timers[index].callback == NULL) || (timers[index].callback == callback))
    {
      timers[index].start = get_tick_count();
      timers[index].callback = callback;
      timers[index].time = millis;
      timers[index].param = ptr;

      for (index = index + 1; index < MAX_TIMER_COUNT; index++) {
        if (timers[index].callback == callback)
          timers[index].callback = NULL;
      }
      return;
    }
  }
  rebootDevice(NULL);
}

void cancel_timer(void(*callback)(void* data)) {
  int index;
  for (index = 0; index < MAX_TIMER_COUNT; index++) {
    if (timers[index].callback == callback) {
      timers[index].callback = NULL;
//      break;
    }
  }
}

bool is_timer_running(void(*callback)(void* data)) {
  int index;
  for (index = 0; index < MAX_TIMER_COUNT; index++) {
    if (timers[index].callback == callback)
      return true;
  }
  return false;
}

uint32_t get_tick_count(void) {

  return (uint32_t)MID_GetTick();
}

void delay_ms(uint32_t ms) {
	
		MID_Delay(ms);
}

void rebootDevice(void * pData) {
		
		MID_NVIC_SystemReset();
}
