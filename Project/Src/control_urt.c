#include "control_urt.h"
#if (__CONTROL_URT_H != 15012022)
#error Sai file control_urt.h
#endif

#include "urt.h"
#include "flash.h"
#include "modbus_rtu.h"
#include "sensor_cal.h"
#include "bus.h"
#include "timer_process.h"

static uint8_t slave_timeout_count[MAX_SLAVE];

/**
* NhatTV sua du lieu trong adc_slave_data = temp_sensor => Khong can chuyen doi adc => temp nua
**/
static uint8_t g_nCountTimeOutTSU01 = DFT_TIMEOUT_TSU01;
static uint8_t g_nMaxSlaveRequest = DFT_MAX_SLAVE_REQUEST;
uint16_t adc_slave_data[MAX_SLAVE][MAX_REG_REQUEST];
uint8_t g_nBitListID = 0xFF;
uint8_t  timeout_rx_urt = 0;

/******************************* Main control TSU01 Sensor ****************************/

void updateCounterTimeOutTSU01(void) {
  
    g_nCountTimeOutTSU01 = parameterToken[TOKEN_TIMEOUT_TSU01][0];
    if (g_nCountTimeOutTSU01 == 0) {
        
        g_nCountTimeOutTSU01 = DFT_TIMEOUT_TSU01;
    }
}

void updateMaxSlaveRequest(void) {
  
    g_nMaxSlaveRequest = parameterToken[TOKEN_MAX_SLAVE_REQUEST][0];
    if (g_nMaxSlaveRequest > MAX_SLAVE || g_nMaxSlaveRequest == 0) {
        g_nMaxSlaveRequest = DFT_MAX_SLAVE_REQUEST;
    }
}

void request_slave_data(void)
{
    static uint8_t nIndexBitID = 0;
    static uint8_t nIndexReg   = 0;
    for (int i = nIndexBitID; nIndexBitID < g_nMaxSlaveRequest; i++) {
      
        if ((g_nBitListID >> nIndexBitID) & 1) {
            break;
        } else if (i == (g_nMaxSlaveRequest - 1)) {
            return;
        }
    }
    SendNormalCmdBus(nIndexBitID, nIndexReg + QUERY_CHANNEL_1);
    if (++slave_timeout_count[nIndexBitID] >= (g_nCountTimeOutTSU01 * 2)) // NhatTV fix 3 -> 6
    {
        slave_timeout_count[nIndexBitID] = 0;
        for (int i = 0; i < MAX_REG_REQUEST; i++)
        {
            adc_slave_data[nIndexBitID][i] = 0xEEEE;
        }
        adc_slave_data[nIndexBitID][7] = 0;
    }
    if (++nIndexReg >= MAX_REG_REQUEST) {
        nIndexReg = 0;
    }
    if (nIndexReg == 0) {
        if (++nIndexBitID >= g_nMaxSlaveRequest) {
            nIndexBitID = 0;
        }
    }      
}

void HandleQueryChannel(void * pData) {
  
    event_rsp_reg_t * pTemp = (event_rsp_reg_t *)pData;
    uint8_t nId = pTemp->id;
    uint16_t nReg = pTemp->reg_index;
    uint16_t nValue = (pTemp->value) & 0x3FFF;
    uint16_t bitVerify = (pTemp->value) & 0xC000;
    if (bitVerify == 0x8000 && pTemp->id < MAX_SLAVE && QUERY_CHANNEL_1 <= nReg && nReg <= QUERY_CHANNEL_8) {
        
        slave_timeout_count[nId] = 0;
        if (nReg <= QUERY_CHANNEL_4) {
            if (nValue == LOW_LIMIT_TEMP || nValue >= HIGH_LIMIT_TEMP) {
                return;
            }
        }
        adc_slave_data[nId][nReg] = nValue;
    }   
}

static event_rsp_param_t g_nParamQuery;

void HandleQueryParam(void * pData) {
    
    event_rsp_param_t * pTemp = (event_rsp_param_t *)pData;
    uint8_t nId = pTemp->id;
    uint16_t nParam = pTemp->param_index;
    uint16_t nValue = pTemp->value;
    if (pTemp->id < MAX_SLAVE && QUERY_T1_RTC_A <= nParam && nParam <= QUERY_ADDRESS) {
        
        g_nParamQuery = *pTemp;
    }
}

event_rsp_param_t GetParamQuery() {
  
    return g_nParamQuery;
}

void convert_data_from_mini_ihub(void)
{
	uint16_t id = 0;
	uint16_t address = 0;
	for(id = 0; id < MAX_SLAVE;  id++)
	{
		address = id * MAX_REG_REQUEST;
		if(adc_slave_data[id][7] == 0)
		{
			ntc_buff_data[address++] = 0xEEEE;
			ntc_buff_data[address++] = 0xEEEE;
			ntc_buff_data[address++] = 0xEEEE;
			ntc_buff_data[address++] = 0xEEEE;
			ntc_buff_data[address++] = 0xEEEE;
			ntc_buff_data[address++] = 0xEEEE;
			ntc_buff_data[address++] = 0xEEEE;
			ntc_buff_data[address++] = adc_slave_data[id][7];
		}
		else
		{
			ntc_buff_data[address++] = adc_slave_data[id][0];
			ntc_buff_data[address++] = adc_slave_data[id][1];
			ntc_buff_data[address++] = adc_slave_data[id][2];
			ntc_buff_data[address++] = adc_slave_data[id][3];
			ntc_buff_data[address++] = adc_slave_data[id][4];
			ntc_buff_data[address++] = adc_slave_data[id][5];
			ntc_buff_data[address++] = adc_slave_data[id][6];
			ntc_buff_data[address++] = adc_slave_data[id][7];
		}
	}
}

/******************************** USER CODE *****************************************/
