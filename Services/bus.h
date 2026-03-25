/*
 * bus.h
 *
 *  Created on: 15 thg 10, 2025
 *      Author: NhatTV
 */

#ifndef __BUS_H__
#define __BUS_H__

#include <stdint.h>
#include <stdbool.h>

#define TYPE_NORMAL_COMMAND                     1
#define TYPE_SPECIAL_COMMAND                    0

#define ADDRESS_BROADCAST                       0x3F

typedef enum {
    /* Command query register */
    QUERY_CHANNEL_1 = 0x00,
    QUERY_CHANNEL_2 = 0x01,
    QUERY_CHANNEL_3 = 0x02,
    QUERY_CHANNEL_4 = 0x03,
    QUERY_CHANNEL_5 = 0x04,
    QUERY_CHANNEL_6 = 0x05,
    QUERY_CHANNEL_7 = 0x06,
    QUERY_CHANNEL_8 = 0x07,
    QUERY_RAW_CHANNEL_1 = 0x08,
    QUERY_RAW_CHANNEL_2 = 0x09,
    QUERY_RAW_CHANNEL_3 = 0x0A,
    QUERY_RAW_CHANNEL_4 = 0x0B,
    QUERY_RAW_CHANNEL_5 = 0x0C,
    QUERY_RAW_CHANNEL_6 = 0x0D,
    QUERY_RAW_CHANNEL_7 = 0x0E,
    
    /* Command query parameter */
    QUERY_T1_RTC_A    = 0x10,
    QUERY_R1_RTC_A    = 0x11,
    QUERY_T2_RTC_A    = 0x12,
    QUERY_R2_RTC_A    = 0x13,
    
    QUERY_T1_RTC_B    = 0x14,
    QUERY_R1_RTC_B    = 0x15,
    QUERY_T2_RTC_B    = 0x16,
    QUERY_R2_RTC_B    = 0x17,
    
    QUERY_T1_RTC_C    = 0x18,
    QUERY_R1_RTC_C    = 0x19,
    QUERY_T2_RTC_C    = 0x1A,
    QUERY_R2_RTC_C    = 0x1B,
    
    QUERY_T1_RTC_D    = 0x1C,
    QUERY_R1_RTC_D    = 0x1D,
    QUERY_T2_RTC_D    = 0x1E,
    QUERY_R2_RTC_D    = 0x1F,
    
    QUERY_TL_RTD_A    = 0x20,
    QUERY_CL_RTD_A    = 0x21,
    QUERY_TH_RTD_A    = 0x22,
    QUERY_CH_RTD_A    = 0x23,
    
    QUERY_LEVEL_LOWER = 0x24,
    QUERY_VOL_LOWER   = 0x25,
    QUERY_LEVEL_UPPER = 0x26,
    QUERY_VOL_UPPER   = 0x27,
    QUERY_VOL_LIMIT   = 0x28,
    QUERY_ADDRESS     = 0x29,
    
    /* Stored command */
    STORED_T1_RTC_A   = 0x80,
    STORED_R1_RTC_A   = 0x81,
    STORED_T2_RTC_A   = 0x82,
    STORED_R2_RTC_A   = 0x83,
    
    STORED_T1_RTC_B   = 0x84,
    STORED_R1_RTC_B   = 0x85,
    STORED_T2_RTC_B   = 0x86,
    STORED_R2_RTC_B   = 0x87,
    
    STORED_T1_RTC_C   = 0x88,
    STORED_R1_RTC_C   = 0x89,
    STORED_T2_RTC_C   = 0x8A,
    STORED_R2_RTC_C   = 0x8B,
    
    STORED_T1_RTC_N   = 0x8C,
    STORED_R1_RTC_N   = 0x8D,
    STORED_T2_RTC_N   = 0x8E,
    STORED_R2_RTC_N   = 0x8F,
    
    STORED_TL_RTD_A   = 0x90,
    STORED_CL_RTD_A   = 0x91,
    STORED_TH_RTD_A   = 0x92,
    STORED_CH_RTD_A   = 0x93,
    
    STORED_LEVEL_LOWER= 0x94,
    STORED_VOL_LOWER  = 0x95,
    STORED_LEVEL_UPPER= 0x96,
    STORED_VOL_UPPER  = 0x97,
    STORED_VOL_LIMIT  = 0x98,
    STORED_ADDRESS    = 0x99,
    
    CALIB_RTC_A       = 0xA0,
    CALIB_RTC_B       = 0xA1,
    CALIB_RTC_C       = 0xA2,
    CALIB_RTC_N       = 0xA3,
    CALIB_NTD         = 0xA4,
    CALIB_LEVEL_METER = 0xA5,
    
    CALIB_DIRECT_RTC_A = 0xA6,
    CALIB_DIRECT_RTC_B = 0xA7,
    CALIB_DIRECT_RTC_C = 0xA8,
    CALIB_DIRECT_RTC_N = 0xA9,
    CALIB_DIRECT_NTD   = 0xAA,
    CALIB_DIRECT_LEVEL_METER = 0xAB,
    
    RESET_ALL_PARAM    = 0xF0,
    REBOOT_SENSOR      = 0xF1
    
} type_cmd_t;

typedef enum {
  
    STORED_DTR_1      = 0x00,
    STORED_DTR_2      = 0x01
} type_special_cmd_t;

typedef struct {
  
    uint16_t data_send;
    uint16_t data_rsp;
} event_rsp_bus_t;

typedef struct {
    
    uint8_t id;
    uint16_t reg_index;
    uint16_t value;
} event_rsp_reg_t;

typedef struct {
    
    uint8_t id;
    uint16_t param_index;
    uint16_t value;
} event_rsp_param_t;

typedef enum {
  
    MODE_IDLE = 0,
    MODE_TRANSMIT,
    MODE_WAITING,
    MODE_RECEIVE,
    MODE_HANDLE
} mode_bus_1_wire_t;

extern mode_bus_1_wire_t g_nModeBus;

void initBus1Wire(void);
void registerCbRevBus(void (*Fn)(void *));
void SendNormalCmdBus(uint8_t nAddress, uint8_t nCmd);
void SendSpecialCmdBus(uint8_t nCmd, uint8_t nData);
void ProcessDetectGPIOBus(void);
void HandleTickTM01(void);

#endif
