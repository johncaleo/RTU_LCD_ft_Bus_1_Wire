#ifndef __FLASH_H
#define __FLASH_H 31082021

#include "MG32x02z_DRV.h"
#include "MG32x02z_ChipInit.h"
#include "MG32x02z_CSC_MID.h"

#include "MG32x02z_MEM_MID.h"
#include "modbus_rtu.h"
#include "main.h"

#define DEV_SAVE_ADDR     0x1A000000
#define ADD_RF_MAPPING	  0x1A000400
#define ADD_OTA_FLAG			0x1A000800
#define ADD_TIMEOUT  			0x1A000C00
#define ADD_SENSOR_TYPE   0x1A001000

#define ADD_BASE_TOKEN				0x1A001400	// NhatTV add
#define EMPTY_VALUE_TOKEN			0xFFFFFFFF  // NhatTV add

#define MAX_DATA_CONFIG   	    5
#define TIMEOUT_RF_INDEX        0
#define TIMEOUT_FI_INDEX        1
#define NTC_VALUE_INDEX         2
#define TIMEOUT_FWD_INDEX       3
#define BAUDRATE_FWD_INDEX      4

#define MAX_SENSOR_CALIB        48

// NhatTV default token, number token : 
typedef enum _token_index_t {
		
		TOKEN_ID = 0,
		TOKEN_PORT = 1,
		TOKEN_MODE = 2,
		TOKEN_PASSWORD = 3,
    TOKEN_TEMP_RF = 4,
    TOKEN_DELTA_RF = 5,
    TOKEN_TIMEOUT_TSU01 = 6,
    TOKEN_MAX_SLAVE_REQUEST = 7,
    TOTAL_TOKEN_FLASH
} token_index_t;

#define ADD_TOKEN(_index)         (ADD_BASE_TOKEN + _index * OFFSET_TOKEN)
#define OFFSET_TOKEN						  0x10

#define NUM_TOKEN									8

#define MAX_TOKEN_LEN							16 // bytes
#define NUM_ID_DEVICE							8 
#define NUM_MODE									1
#define NUM_PORT									4
#define NUM_PASSWORD							4
#define NUM_LEN_TEMP_RF           2
#define NUM_LEN_DELTA_RF          2
#define NUM_LEN_TIMEOUT_TSU01     1
#define NUM_LEN_MAX_SLAVE_REQUEST 1

#define DFT_TEMP_RF_HIGH          0x01 // 50.0 C
#define DFT_TEMP_RF_LOW           0xF4
#define DFT_DELTA_RF_HIGH         0x00 // 3.0 C
#define DFT_DELTA_RF_LOW          0x1E
#define DFT_TIMEOUT_TSU01         10   // Counter
#define DFT_MAX_SLAVE_REQUEST     4

void MX_FLASH_Init(void);
void FLASH_save_slave_ID(void);
void FLASH_read_slave_ID(void);
void FLASH_save_mapping_ID(void);
void FLASH_save_ota_flag(void);
void FLASH_save_timeout(void);
void FLASH_save_sensor_calib(void);

void initParameterToken(void * pData);
void initDftParameter(void * pData);
uint32_t readTokenFlash(uint32_t nAddr); // NhatTV add
void restoreTokenFlash(uint8_t * pData, uint32_t nLength); // NhatTV add
void writeTokenFlash(uint8_t *pData, uint32_t nLength); // NhatTV add

extern uint8_t slave_ID;
extern uint32_t rf_id_mapping[MAX_MAPPING_SENSOR];
extern uint32_t ota_flag;
extern uint32_t save_data_config[MAX_DATA_CONFIG];
extern int32_t sensor_calib_config[MAX_SENSOR_CALIB];
extern uint8_t parameterToken[NUM_TOKEN][MAX_TOKEN_LEN];
#endif
