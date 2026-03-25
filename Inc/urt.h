#ifndef __URT_H
#define __URT_H 18122021

#include "main.h"
#include "MG32x02z__Common_DRV.H"

#include "MG32x02z_CSC_MID.h"
#include "MG32x02z_URT_MID.h"


void MX_URT1_Init(void); 
void MX_URT0_Init(void);
void MX_URT4_Init(void);
void MX_URT2_Init(void);
void MX_URT5_Init(uint32_t baudrate);
void MX_URT6_Init(void); // NhatTV add URT6 Debug
void MX_URT7_Init(void); // NhatTV add URT7 Debug
void sendDataURT1(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut);
void sendDataURT_Core(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut);
void sendDataURT4(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut);
void sendDataURT6(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut);
extern URT_HandleTypeDef  mURT0,mURT1,mURT5,mURT2,mURT6, mURT4, mURT7;

#endif
