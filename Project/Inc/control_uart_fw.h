#ifndef __MT856_FW_H
#define __MT856_FW_H 11102022

#include "stdint.h"

//#define RX_BUFF_FW_SIZE    256
#define RX_BUFF_FW_SIZE    	 512   // NhatTV comment

///////////////////////////////

void FW_Rx_URT(uint8_t data);
void FW_Polling(void);
void FW_device_timeout(void);
void Check_Rsp_FWD(uint8_t * pData);

#endif
