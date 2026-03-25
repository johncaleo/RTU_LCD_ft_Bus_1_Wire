#ifndef __MT856_FI_H
#define __MT856_FI_H 10102022

#include "stdint.h"

#define RX_BUFF_FI_SIZE    1
//#define RX_BUFF_FI_SIZE    512  // NhatTV comment

#define START_BYTE_HIGH    0xA5
#define START_BYTE_LOW     0x5A

typedef struct
{
	uint8_t start_high;
	uint8_t start_low;
	uint8_t length;
	uint8_t nouse;
	uint8_t fi_id[4];
	uint8_t unuse[8];
	uint8_t data_A_low;
	uint8_t data_A_high;
	
	uint8_t data_B_low;
	uint8_t data_B_high;
	
	uint8_t data_C_low;
	uint8_t data_C_high;
	
	uint8_t data_D_low;
	uint8_t data_D_high;
	
	uint8_t unuse2;
	
	uint8_t data_E_low;
	uint8_t data_E_high;
	uint8_t unuse3[4];
  uint8_t crc_16_high;
	uint8_t crc_16_low;
	
}s_modbus_message_fi;

///////////////////////////////
#define MAX_LENGTH_FI   				29
void FI_Rx_URT(uint8_t data);
void FI_Polling(void);
void FI_device_timeout(void);
uint16_t CRC_FI(uint8_t *data, uint16_t len);
#endif
