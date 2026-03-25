#ifndef __MT856_RF_H
#define __MT856_RF_H 10102022

#include "stdint.h"

#define RX_BUFF_RF_SIZE    						32

///////////////////////////////
#define MAX_LENGTH_RF   				25
#define MAX_LENGTH_RF_2   			7
#define SEND_DATA_TYPE   				0
#define DEVICE_HUMD_TYPE   			0x02
#define REQUEST_RF_ID           0xFFFFFFFF
void RF_Rx_URT(uint8_t data);
void RF_Polling(void);
void RF_device_timeout(void);
void initTempAlarmRF(void);
void reInitTempAlarmRF(void);
void configTempRF(uint16_t nTemp);
void configDeltaTempRF(uint16_t nDeltaTemp);
#endif
