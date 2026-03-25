#ifndef __ADC_H
#define __ADC_H 28082021

#include "main.h"
#include "MG32x02z__Common_DRV.H"
#include "MG32x02z_ADC_DRV.H"
#include "MG32x02z_ADC_Init.h"

#include "MG32x02z_CSC_MID.h"
#include "MG32x02z_ADC_MID.h"

#define 	SUM_ADC_CH		16
#define 	MIN_ADC_VALUE	10
#define 	MAX_NTC_TEMP	870
#define 	MIN_NTC_TEMP	-400

#define LOG10_E                             (0.434f)
#define ADC_RANGE                           (4096.0f)
#define VCC                                 (5000)                      //[mV]
#define PIPE_R_Const                        (10.0f)                      //[KOhm] dien tro noi tiep voi sensor ti?p v?i sensor
#define PIPE_Beta_Const                     (3950.0f)                //[KOhm] he so beta
#define PIPE_T0                             (25.0f + 273.15f)          //Nhiet do tai T0
#define PIPE_R_T0                           (100.0f)

void MX_ADC0_Init(void);
void ADC0_update(void);
void MX_ADC_Deinit(void);
void get_NTC_value(void);
int16_t temp_sensor_calc(int32_t adc_val,float pipe_r_t0);
#endif
