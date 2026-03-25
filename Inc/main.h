#ifndef __MAIN_H
#define __MAIN_H


#include "stdint.h"
#include "stdio.h"

#define IRQHandler_Middleware_Level_
#define MG32x02z_ConfigerWizard_CSC
#define MG32x02z_IRQ_Handler_
#define MG32x02z_SYSTICK_Middleware_Level_IRQ_

/*************** LED STT ***************/

#define LED_STT1_STRUCT                       PIND(1)
#define LED_STT1_PIN                          PD1
#define LED_STT2_STRUCT                       PIND(0)
#define LED_STT2_PIN                          PD0

#define WDT_HARDWARE_STRUCT                   PINB(6)
#define WDT_HARDWARE_PIN                      PB6

// NhatTV comment Pin control RS485
//#define RS485_DIR_STRUCT                      PINB(12)
//#define RS485_DIR_PIN                         PB12

//#define RS485_SAVLE_DIR_STRUCT                PINB(4)
//#define RS485_SLAVE_DIR_PIN                   PB4

//#define RS485_FWD_DIR_STRUCT                  PINC(2)
//#define RS485_FWD_DIR_PIN                     PC2

/*************** CONTROL - OUT ***************/

/*************** BUTTON - INPUT ***************/
#define DATA_IN1_STRUCT                       PINC(9)
#define DATA_IN1_PIN                          PC9
#define DATA_IN2_STRUCT                       PINC(8)
#define DATA_IN2_PIN                          PC8
#define DATA_IN3_STRUCT                       PINC(7)
#define DATA_IN3_PIN                          PC7
#define DATA_IN4_STRUCT                       PINB(9)
#define DATA_IN4_PIN                          PB9
#define DATA_IN5_STRUCT                       PINB(15)
#define DATA_IN5_PIN                          PB15
#define DATA_IN6_STRUCT                       PINB(7)
#define DATA_IN6_PIN                          PB7

#define DATA_OUT1_STRUCT                      PINA(11)
#define DATA_OUT1_PIN                         PA11
#define DATA_OUT2_STRUCT                      PINA(12)
#define DATA_OUT2_PIN                         PA12
#define DATA_OUT3_STRUCT                      PINA(13)
#define DATA_OUT3_PIN                         PA13
#define DATA_OUT4_STRUCT                      PINA(14)
#define DATA_OUT4_PIN                         PA14

#endif
