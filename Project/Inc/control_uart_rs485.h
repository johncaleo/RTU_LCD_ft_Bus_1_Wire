#ifndef __MT856_COM485_H
#define __MT856_COM485_H 10102022

#include "stdint.h"

#define RX_BUFF_485_SIZE    						255

///////////////////////////////
#define MAX_LENGTH   				8
#define PORT_FI   				  0x01
#define PORT_RS485   				0x02

void RS485_Rx_URT(uint8_t data);
void RS485_Polling(void);
#endif
