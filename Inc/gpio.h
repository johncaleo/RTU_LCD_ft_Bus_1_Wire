#ifndef __GPIO_H
#define __GPIO_H 28082021

#include "main.h"
#include "MG32x02z__Common_DRV.H"
#include "MG32x02z_GPIO_DRV.h"
#include "MG32x02z_CSC_MID.h"
#include "MG32x02z_GPIO_MID.h"

/* NhatTV add */
#define PIN_BIT(_index)							(1 < (_index))
#define GPIO_LED_ON									0
#define GPIO_LED_OFF								1
#define GPIO_PIN_RESET							0
#define GPIO_PIN_SET								1

void MX_GPIO_Init(void);
void MX_GPIO_STOP_init(void);
void initOutputGPIO(Pin_Struct* PINX, uint32_t GPIO_Pin);
void initPinAFS(Pin_Struct* PINX, uint32_t GPIO_Pin, uint8_t AFS);
void initInputGPIO(Pin_Struct* PINX, uint32_t GPIO_Pin);
uint8_t getStatePin(GPIO_Struct* GPIOX, uint32_t GPIO_Pin);
uint16_t getStatePort(GPIO_Struct* GPIOX);

#endif
