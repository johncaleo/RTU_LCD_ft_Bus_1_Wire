#ifndef __CONTROL_URT_H
#define __CONTROL_URT_H 15012022


#include "main.h"
#include "MG32x02z_DRV.h"
#include "MG32x02z_ChipInit.h"
#include "MG32x02z_CSC_MID.h"

#include "stdio.h"
#include "bus.h"

#define MAX_REG_REQUEST                   8
#define LOW_LIMIT_TEMP                    1
#define HIGH_LIMIT_TEMP                   2000 // 200 do C
#define MAX_SLAVE                         8

void updateCounterTimeOutTSU01(void);
void updateMaxSlaveRequest(void);
void HandleQueryChannel(void * pData);
void HandleQueryParam(void * pData);
event_rsp_param_t GetParamQuery();
void request_slave_data(void);
void convert_data_from_mini_ihub(void);

#endif

