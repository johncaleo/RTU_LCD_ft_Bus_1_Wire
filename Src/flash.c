#include "flash.h"

extern MEM_ProcessTypeDef mMEM;
uint8_t slave_ID;
uint32_t rf_id_mapping[MAX_MAPPING_SENSOR];
uint32_t ota_flag = 0;
uint32_t save_data_config[MAX_DATA_CONFIG];
int32_t sensor_calib_config[MAX_SENSOR_CALIB];
uint8_t parameterToken[NUM_TOKEN][MAX_TOKEN_LEN];
static const uint8_t numberLenToken[NUM_TOKEN] = {NUM_ID_DEVICE, NUM_PORT, NUM_MODE, NUM_PASSWORD, NUM_LEN_TEMP_RF, NUM_LEN_DELTA_RF};

MID_StatusTypeDef MID_MEM_FlashProgramArray(uint32_t Address, uint32_t *DataSave, uint32_t Length)
{
    MID_StatusTypeDef status = MID_OK;
		uint32_t lCount;
    uint32_t *lptrDest_addr;

    /* Process Locked */
    __MID_LOCK(&mMEM);

    /* Check the parameters */
    assert_param(IS_MEM_PROGRAM_ADDRESS(Address));

    /* Check IHRCO is Enable */
    if(MID_CSC_GetCK_IHRCOFreq() == 0)
    {
        mMEM.ErrorCode |= MEM_ERROR_IHRCO;
        return MID_ERROR;
    }
		
		lptrDest_addr = (uint32_t *)Address;
		lCount = 0;

    /* Check Program on Word Address */
    if((Address & 0x00000003) != 0)
        return MID_ERROR;

    /* Wait for last operation to be completed */
    status = MID_MEM_WaitForLastOperation(MEM_TIMEOUT_VALUE);

//    if(status == MID_OK)
//    {
        /* MEM Register Write UnProtect*/
        __MID_MEM_UNPROTECT();

        /* MEM Flash Write Enable */
        __MID_MEM_ENABLE();

        /* MEM Flash Write Access Space Enable */
        __MID_MEM_ACCESS_ENABLE(MEM_ACCESS_IAP_WRITE | MEM_ACCESS_AP_WRITE | MEM_ACCESS_ISPD_WRITE);

        /* MEM Flash Write Mode Config */
        __MID_MEM_SET_WRITE_MODE(MEM_WRITE_MODE_PROGRAM);

        /* MEM Flash Write Sequence Key Single or Multiple*/
        __MID_MEM_SET_MULTIPLE_WRITE_SEQUENCE();

				do{
					// Mem Flag Clear.
					__MID_MEM_CLEAR_FLAG(MEM_FLAG_EOP | MEM_FLAG_WRE);
					__ISB();

					*lptrDest_addr = *DataSave;
					
					if(__MID_MEM_GET_FLAG(MEM_FLAG_EOP | MEM_FLAG_WRE) != MEM_FLAG_EOP)
					{
						status = MID_ERROR;
						break;
					}
					
					DataSave++;
					lptrDest_addr++;
					}while(++lCount < Length);

        /* MEM Register Write Protect*/
        __MID_MEM_UNPROTECT();

        /* MEM Flash Write Mode Config */
        __MID_MEM_SET_WRITE_MODE(MEM_WRITE_MODE_STANBY);

        /* MEM Flash Write Access Space Disable */
        __MID_MEM_ACCESS_DISABLE(MEM_ACCESS_IAP_WRITE | MEM_ACCESS_AP_WRITE | MEM_ACCESS_ISPD_WRITE);

        /* Wait for last operation to be completed */
        status = MID_MEM_WaitForLastOperation(MEM_TIMEOUT_VALUE);

        /* If the program operation is completed, disable the PG Bit */
        __MID_MEM_DISABLE();

        /* MEM Register Write Protect*/
        __MID_MEM_PROTECT();
//    }

    /* Process Unlocked */
    __MID_UNLOCK(&mMEM);

    return status;
}

void MX_FLASH_Init(void)
{
	MID_MEM_ConfigIAPSize(6144);
}

void FLASH_save_slave_ID(void)
{
	//
	MID_MEM_Unlock();
	MID_MEM_FlashPageErase(DEV_SAVE_ADDR);
	MID_MEM_FlashProgramArray(DEV_SAVE_ADDR, (uint32_t*)(&slave_ID), 1);
	MID_MEM_Lock();
}

void FLASH_save_mapping_ID(void)
{
	//
	MID_MEM_Unlock();
	MID_MEM_FlashPageErase(ADD_RF_MAPPING);
	MID_MEM_FlashProgramArray(ADD_RF_MAPPING, rf_id_mapping, MAX_MAPPING_SENSOR);
	MID_MEM_Lock();
}

void FLASH_save_ota_flag(void)
{
	//
	MID_MEM_Unlock();
	MID_MEM_FlashPageErase(ADD_OTA_FLAG);
	MID_MEM_FlashProgramArray(ADD_OTA_FLAG, &ota_flag, 1);
	MID_MEM_Lock();
}

void FLASH_save_timeout(void)
{
	//
	MID_MEM_Unlock();
	MID_MEM_FlashPageErase(ADD_TIMEOUT);
	MID_MEM_FlashProgramArray(ADD_TIMEOUT, (uint32_t*)save_data_config, MAX_DATA_CONFIG);
	MID_MEM_Lock();
}

void FLASH_save_sensor_calib(void)
{
	//
	MID_MEM_Unlock();
	MID_MEM_FlashPageErase(ADD_SENSOR_TYPE);
	MID_MEM_FlashProgramArray(ADD_SENSOR_TYPE, (uint32_t*)sensor_calib_config, MAX_SENSOR_CALIB);
	MID_MEM_Lock();
}

void FLASH_read_slave_ID(void)
{
	slave_ID = *((uint8_t*)(DEV_SAVE_ADDR));
	
	for(uint8_t i = 0; i < MAX_DATA_CONFIG; i++)
	{
		save_data_config[i] = *((uint32_t*)(ADD_TIMEOUT + i*4));
	}
	
	for(uint8_t i = 0; i < MAX_MAPPING_SENSOR; i++)
	{
		rf_id_mapping[i] = *((uint32_t*)(ADD_RF_MAPPING + i*4));
    // NhatTV add check
//    if(i == 0 || i == 5 || i == 17) {
//        if(rf_id_mapping[i] == 0 || rf_id_mapping[i] == 0xFFFFFFFF) {
//            
//            rf_id_mapping[i] = 0xAA00 | i;
//        }
//    } 
	}
  
	for(uint8_t i = 0; i <  MAX_SENSOR_CALIB; i++)
	{
		sensor_calib_config[i] = *((uint32_t*)(ADD_SENSOR_TYPE + i*4));
	}
	if(slave_ID == 0xFF)
	{
		slave_ID = 0x01;
		FLASH_save_slave_ID();
	}
	if(save_data_config[TIMEOUT_RF_INDEX] == 0xFFFFFFFF)
	{
		save_data_config[TIMEOUT_RF_INDEX] = 1800; // NhatTV edit 300 => 600
		save_data_config[TIMEOUT_FI_INDEX] = 1200;
		save_data_config[NTC_VALUE_INDEX] =  10;
		save_data_config[TIMEOUT_FWD_INDEX] = 2;
		save_data_config[BAUDRATE_FWD_INDEX] =  96;
		FLASH_save_timeout();
	}
	if(sensor_calib_config[0] == 0xFFFFFFFF)
	{
		for(uint8_t i = 0; i < 8 ; i++)
		{
			sensor_calib_config[i*6] = -400;
			sensor_calib_config[i*6+1] = 850;
			sensor_calib_config[i*6+2] = 0;
			sensor_calib_config[i*6+3] = -400;
			sensor_calib_config[i*6+4] = 850;
			sensor_calib_config[i*6+5] = 0;
		}
		FLASH_save_sensor_calib();
	}
}

/**
* @ Flash data LCD - NhatTV add
**/

/**
* @ Init parameter : read flash -> RAM
**/
void initParameterToken(void * pData) {
	
    (void)pData;
		initDftParameter(NULL);
		if(readTokenFlash(ADD_BASE_TOKEN) == EMPTY_VALUE_TOKEN) {
				
				writeTokenFlash(&parameterToken[0][0], OFFSET_TOKEN * NUM_TOKEN);
		} else {
				restoreTokenFlash(&parameterToken[0][0], OFFSET_TOKEN * NUM_TOKEN);
		}
}

/**
* @ Init default token parameter
**/
void initDftParameter(void * pData) {
		
		uint8_t i;
		memset(&parameterToken[0][0], 0xFF, OFFSET_TOKEN * NUM_TOKEN);
		for(i = 0; i < numberLenToken[TOKEN_ID]; i++) {
				
				parameterToken[TOKEN_ID][i] = i + 1; 		// 12345678
		}
		for(i = 0; i < numberLenToken[TOKEN_PORT]; i++) {
				
				parameterToken[TOKEN_PORT][i] = 8; 			// 8888
		}
		parameterToken[TOKEN_MODE][0] = 0; 					// 3G/4G
		for(i = 0; i < numberLenToken[TOKEN_PASSWORD]; i++) {
				
				parameterToken[TOKEN_PASSWORD][i] = 0;  // 0000
		}
    parameterToken[TOKEN_TEMP_RF][0] = DFT_TEMP_RF_HIGH;
    parameterToken[TOKEN_TEMP_RF][1] = DFT_TEMP_RF_LOW;
    parameterToken[TOKEN_DELTA_RF][0] = DFT_DELTA_RF_HIGH;
    parameterToken[TOKEN_DELTA_RF][1] = DFT_DELTA_RF_LOW;
    parameterToken[TOKEN_TIMEOUT_TSU01][0] = DFT_TIMEOUT_TSU01;
    parameterToken[TOKEN_MAX_SLAVE_REQUEST][0] = DFT_MAX_SLAVE_REQUEST;
}

uint32_t readTokenFlash(uint32_t nAddr) {
	
		if(nAddr >= ADD_BASE_TOKEN && nAddr < (ADD_BASE_TOKEN + 0x400)) {
				
				uint32_t nValue;
				memcpy(&nValue, (uint8_t*)(nAddr), 4);
				return nValue;
		}
}

void restoreTokenFlash(uint8_t * pData, uint32_t nLength) {

		memcpy(pData, (uint8_t*)(ADD_BASE_TOKEN), nLength);
}

void writeTokenFlash(uint8_t *pData, uint32_t nLength) {
	
		MID_MEM_Unlock();
		MID_MEM_FlashPageErase(ADD_BASE_TOKEN);
		MID_MEM_FlashProgramArray(ADD_BASE_TOKEN, (uint32_t*)pData, nLength/4);
		MID_MEM_Lock();		
}
