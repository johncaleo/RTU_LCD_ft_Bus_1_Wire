#include "sensor_cal.h"
#include "rise_compute.h"
#include "flash.h"

#define RES_ADC_SCALE               (4096)
#define MIN_SENSOR_ADC               (10)

uint32_t sensor_calc_value(uint32_t voltage,uint8_t index_IHUB,uint8_t index_SENSOR)
{ 
   uint32_t temperature = 0;
   uint32_t conv_vol = voltage;
	 if(conv_vol < MIN_SENSOR_ADC)
	 {

		 return 0;
	 }
	 else
	 {
		 conv_vol = (uint32_t)(((voltage*5000) / (RES_ADC_SCALE)));
		 temperature = vsm_rise_compute(conv_vol, SUP_P300_MIN_VOL, sensor_calib_config[index_IHUB*6 + index_SENSOR*3 ], SUP_P300_MAX_VOL, sensor_calib_config[index_IHUB*6 + index_SENSOR*3 +1]);
		 temperature = temperature + sensor_calib_config[index_IHUB*6 + index_SENSOR*3 + 2];
		 //temperature = vsm_rise_compute(conv_vol, SUP_P300_MIN_VOL, SUP_P300_MIN_VALUE, SUP_P300_MAX_VOL, SUP_P300_MAX_VALUE);
		 return (temperature);
	 }
}
