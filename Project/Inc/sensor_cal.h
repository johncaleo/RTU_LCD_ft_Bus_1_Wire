#ifndef __SENSOR_CAL_H
#define __SENSOR_CAL_H 832021

#include "stdint.h"

/***************** Macros (Inline Functions) Definitions *********************/
#define SUP_P300_MIN_VALUE            (int32_t)(-200)           
#define SUP_P300_MAX_VALUE            (int32_t)(500)             

#define SUP_P300_MIN_VOL              400           // mVol
#define SUP_P300_MAX_VOL              2000          // mVol

uint32_t sensor_calc_value(uint32_t voltage,uint8_t index_IHUB,uint8_t index_SENSOR);

#endif

