/*
 * bus.c
 *
 *  Created on: 15 thg 10, 2025
 *      Author: NhatTV
 */

#include "bus.h"
#include "gpio.h"
#include "tim.h"
#include "timer_process.h"

#define GPIO_BUS_STRUCT                 PINB(8)
#define GPIO_BUS_PIN                    8
#define BUS_SET                         GPIOB->OUT.W |= 1 << 8
#define BUS_RESET                       GPIOB->OUT.W &= ~(1 << 8)
#define BUS_STATE                       PB8

#define LEVEL_LOW_BUS                   0
#define LEVEL_HIGH_BUS                  1

#define MAX_PULSE_TX_BUS                (80)

static uint16_t g_nTickBus = 0;
static uint16_t g_nDataRevBus = 0x0000;
static uint16_t g_nDataSendBus = 0x0000;
mode_bus_1_wire_t g_nModeBus;
bool g_nFlagTickBus;

static void (*HandleRevBus)(void * pData);

static void InitOutGPIOBus(void);
static void InitInGPIOBus(void);
/**********************************************************************/

/**
* @ Init driver gpio
**/
void initBus1Wire(void) {
    
    g_nModeBus = MODE_IDLE;
    g_nFlagTickBus = FALSE;
//    GPIO_InitTypeDef        PINX_InitStruct;
//    PINX_InitStruct.Mode		   			= GPIO_MODE_PUSHPULL_O;
//    PINX_InitStruct.Pull          	= GPIO_NOPULLUP;
//    PINX_InitStruct.Speed          	= GPIO_SPEED_LOW;
//    PINX_InitStruct.FilterDivider  	= GPIO_FILTERDIVIDER_BYPASS;
//    PINX_InitStruct.Inverse        	= GPIO_INVERSE_DISABLE;
//    PINX_InitStruct.Alternate 			= 0;
//    MID_GPIO_Pin_Init(PINB(8), &PINX_InitStruct);
    initOutputGPIO(GPIO_BUS_STRUCT, GPIO_BUS_PIN);
}

void registerCbRevBus(void (*Fn)(void *)) {
  
    HandleRevBus = Fn;
}

void SendNormalCmdBus(uint8_t nAddress, uint8_t nCmd) {
    /* Format cmd
      1 | XXXXXX | Type | AAAAAAAA
      XXXXXX : 6 bit address
      AAAAAAAA : 8 bit command
      Type normal = 1
    */
    uint16_t nTemp = 0x8100;
    nTemp |= nAddress << 9;
    nTemp |= nCmd;
    g_nDataSendBus = nTemp;
    g_nTickBus = 0;
    InitOutGPIOBus();
    g_nModeBus = MODE_TRANSMIT;
    StartTM01Interrupt();
}

void SendSpecialCmdBus(uint8_t nCmd, uint8_t nData) {
   /* Format cmd
      1 | XXXXXX | Type | AAAAAAAA
      XXXXXX : 6 bit command
      AAAAAAAA : 8 bit value
      Type special = 0
    */
    uint16_t nTemp = 0x8100;
    nTemp |= nCmd << 9;
    nTemp |= nData;
    g_nDataSendBus = nTemp;
    g_nTickBus = 0;
    InitOutGPIOBus();
    g_nModeBus = MODE_TRANSMIT;
    StartTM01Interrupt();
}

void ProcessDetectGPIOBus(void) {

    if (BUS_STATE == LEVEL_LOW_BUS) { // Start receive data
        
        g_nDataRevBus = 0x0000;
        g_nTickBus = 0;
        g_nModeBus = MODE_RECEIVE;
        ResetTM01Counter();
    }
}

void HandleTickTM01(void) {
    
    g_nTickBus++;
    if (g_nModeBus == MODE_TRANSMIT) {
        
        if (g_nTickBus == 1)
        {
            BUS_RESET;
        }
        else if (g_nTickBus == 3)
        {
            BUS_SET;
        } else if (g_nTickBus % 2 == 1) {
          
            uint8_t nIndexBit = g_nTickBus / 4 - 1;
            uint8_t nIndexManchester = (g_nTickBus % 4 == 3);
            uint8_t nData = (g_nDataSendBus >> (15 - nIndexBit)) & 1;

            if (nIndexBit <= 15) {
                uint8_t bitOut = nData ^ !nIndexManchester;
                if (bitOut) {
                    BUS_SET;
                } else {
                    BUS_RESET;
                }
            } else if (nIndexBit == 16) {
                BUS_SET;
            } else if (nIndexBit > 18) {
                g_nTickBus = 0;
                g_nModeBus = MODE_WAITING;
                InitInGPIOBus();
            }
        }
    }
    else if (g_nModeBus == MODE_WAITING) {
        
        if (g_nTickBus >= (MAX_PULSE_TX_BUS * 3)) {
            
            g_nModeBus = MODE_IDLE;
            g_nTickBus = 0;
            StopTM01Interrupt();
        }
    } 
    else if (g_nModeBus == MODE_RECEIVE) {
        if (g_nTickBus < 4) {
          
            return;
        }
        uint8_t nIndexBit = g_nTickBus / 4 - 1;
        if ((g_nTickBus % 4 == 3) && (nIndexBit <= 15)) {
            uint16_t mask = 1 << (15 - nIndexBit);
            if (BUS_STATE)
                g_nDataRevBus |= mask;
            else
                g_nDataRevBus &= ~mask;
        }
        if (g_nTickBus == MAX_PULSE_TX_BUS) {
            
            if (HandleRevBus != NULL) {
                event_rsp_bus_t nEvent = {
                    .data_send = g_nDataSendBus,
                    .data_rsp  = g_nDataRevBus
                };
                HandleRevBus(&nEvent);
                g_nDataSendBus = 0x0000;
            }
            g_nModeBus = MODE_HANDLE;
            g_nTickBus = 0;
            StopTM01Interrupt();
        }
    }
    if ((g_nTickBus >= (MAX_PULSE_TX_BUS * 4)) && g_nModeBus != MODE_IDLE) {
        g_nModeBus = MODE_IDLE;
        StopTM01Interrupt();
    }
}

static void InitOutGPIOBus(void) {
  
//    GPIO_BUS_STRUCT->CR.W |= GPIO_MODE_PUSHPULL_O;
    GPIO_InitTypeDef        PINX_InitStruct;
    PINX_InitStruct.Mode		   			= GPIO_MODE_PUSHPULL_O;
    PINX_InitStruct.Pull          	= GPIO_NOPULLUP;
    PINX_InitStruct.Speed          	= GPIO_SPEED_LOW;
    PINX_InitStruct.OUTDrive       	= GPIO_OUTDRIVE_LEVEL0;
    PINX_InitStruct.FilterDivider  	= GPIO_FILTERDIVIDER_BYPASS;
    PINX_InitStruct.Inverse        	= GPIO_INVERSE_DISABLE;
    PINX_InitStruct.Alternate 			= 0;
    MID_GPIO_Pin_Init(PINB(8), &PINX_InitStruct);
}

static void InitInGPIOBus(void) {
      
//    GPIO_BUS_STRUCT->CR.W |= GPIO_MODE_DIGITAL_I;
    GPIO_InitTypeDef        PINX_InitStruct;
  	PINX_InitStruct.Mode		   			= GPIO_MODE_DIGITAL_I;
    PINX_InitStruct.Pull          	= GPIO_NOPULLUP;
    PINX_InitStruct.Speed           = GPIO_SPEED_LOW;
    PINX_InitStruct.FilterDivider  	= GPIO_FILTERDIVIDER_BYPASS;
    PINX_InitStruct.Inverse        	= GPIO_INVERSE_DISABLE;
    PINX_InitStruct.Alternate 			= 0;
    MID_GPIO_Pin_Init(PINB(8), &PINX_InitStruct);
}