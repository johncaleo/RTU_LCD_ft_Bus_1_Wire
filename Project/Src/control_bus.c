/*
 * control_bus.c
 *
 *  Created on: 22 thg 10, 2025
 *      Author: NhatTV
 */

#include "control_bus.h"
#include "bus.h"
#include "control_urt.h"

static void HandleRevBus(void * pData);
event_rsp_bus_t g_nEventBus;

/************************* Main control bus ******************************/

void initControlBus(void) {
  
    initBus1Wire();
    registerCbRevBus(HandleRevBus);
}

void ProcessControlBus(void) {
 
    if (g_nModeBus == MODE_WAITING) {
      
        ProcessDetectGPIOBus();
    }
    else if (g_nModeBus == MODE_HANDLE) {
        
        uint8_t nType = (g_nEventBus.data_send >> 8) & 1;
        if (nType == TYPE_NORMAL_COMMAND) {
            
            uint8_t nAddress = (g_nEventBus.data_send >> 9) & 0x3F; 
            uint8_t nCommand = g_nEventBus.data_send & 0xFF;
            if (QUERY_CHANNEL_1 <= nCommand && nCommand <= QUERY_CHANNEL_8) {
                
                event_rsp_reg_t event = {
                    .id = nAddress,
                    .reg_index = nCommand - QUERY_CHANNEL_1,
                    .value = g_nEventBus.data_rsp
                };
                HandleQueryChannel(&event);
            }
            if (QUERY_T1_RTC_A <= nCommand && nCommand <= QUERY_ADDRESS) {
                
                event_rsp_param_t event = {
                    .id = nAddress,
                    .param_index = nCommand - QUERY_T1_RTC_A,
                    .value = g_nEventBus.data_rsp
                };
                HandleQueryParam(&event);
            }
        }
        else if (nType == TYPE_SPECIAL_COMMAND) {
            
        }
        g_nModeBus = MODE_IDLE;
    }
}

static void HandleRevBus(void * pData) {

    g_nEventBus = *(event_rsp_bus_t *)pData;
}
