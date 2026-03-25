#ifndef __TIM_H
#define __TIM_H 28082021

#include "main.h"
#include "MG32x02z__Common_DRV.H"

#include "MG32x02z_CSC_MID.h"
#include "MG32x02z_TM_MID.h"

#define DUTY_CYCLE_PWM          1024
#define SCALE_PERCENT_PWM       10 // (DUTY_CYCLE_PWM/ 100)

void MX_TIM01_Init(void);
void ResetTM01Counter(void);
void StartTM01Interrupt(void);
void StopTM01Interrupt(void);
void MX_TIM16_Init(void); // tick 1ms
void initPWMTM20(void);
void startPWMTM20(void * pData);
void stopPWMTM20(void * pData);
void updatePWMTM20(uint8_t nPercent);
#endif
