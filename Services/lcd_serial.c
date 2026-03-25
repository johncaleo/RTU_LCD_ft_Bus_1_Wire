/*
 * lcd_serial.c
 *
 *  Created on: 21 thg 12, 2024
 *      Author: NhatTV
 */

#include <string.h>
#include "timer_process.h"
#include "lcd_display.h"
#include "lcd_serial.h"
#include "urt.h"
#include "flash.h"
#include "modbus_rtu.h"

#define LENGTH_BUF_RX									300 // Giam buffer tu 512 xuong 300 byte
#define KEY 													0x3A

#define START_BYTE										0xAA
#define END_BYTE											0x55
#define EMPTY_VALUE										0xFF
#define FCODE_BYTE										0x01
#define TYPE_FLOAT										0x01
#define LEN_REGISTER									0x03
#define LEN_ACK_PAYLOAD								16
#define LEN_ACK_ENCRYPT_PAYLOAD				5

#define PHASE_A_VOL_CH1_REG						0x1001
#define PHASE_B_VOL_CH1_REG						0x1003
#define PHASE_C_VOL_CH1_REG						0x1005
#define PHASE_A_CUR_CH1_REG						0x100F
#define PHASE_B_CUR_CH1_REG						0x1011
#define PHASE_C_CUR_CH1_REG						0x1013
#define ZERO_SEQUENCE_CH1_REG         0x1015
#define PHASE_A_COS_CH1_REG						0x102F
#define PHASE_B_COS_CH1_REG						0x1031
#define PHASE_C_COS_CH1_REG						0x1033
#define ENERGY_PA_CH1_REG							0x103D
#define ENERGY_PRA_CH1_REG						0x1045
#define ENERGY_PFR_CH1_REG						0x104D
#define ENERGY_PRR_CH1_REG						0x1055

#define OFFSET_BASE_REG								0x1000

#define TEMP_A_MBA_REG								0xA001
#define TEMP_B_MBA_REG								0xA002
#define TEMP_C_MBA_REG								0xA003
#define TEMP_A_MCCB_REG								0xA004
#define TEMP_B_MCCB_REG								0xA005
#define TEMP_C_MCCB_REG								0xA006

#define TEMP_RTC_A_CH1_REG						0x010000
#define TEMP_RTC_B_CH1_REG						0x010001
#define TEMP_RTC_C_CH1_REG						0x010002
#define TEMP_RTC_N_CH1_REG						0x010003
#define TEMP_RTD_A_CH1_REG						0x010004
#define TEMP_RTD_B_CH1_REG						0x010005
#define RESERVE_CH1_REG								0x010006
#define STATE_CONNECT_CH1_REG					0x010007

#define RESTORE_PASSWORD_REGISTER     0xFFFFFE

/* Index format MSG URT 7 RX */
/*
* Start byte | Len low | Len high | Fcode | Count Reg | [ Payload ] | Crc low | Crc high | End byte
*/
#define START_BYTE_INDEX							0
#define LEN_LOW_INDEX									1
#define LEN_HIGH_INDEX								2
#define FCODE_INDEX										3
#define LEN_REG_INDEX									4
#define TYPE_DATA_INDEX								5
#define START_DATA_INDEX							6

static uint8_t bufferRX[LENGTH_BUF_RX] = {0};
static uint8_t bufferRXHandle[LENGTH_BUF_RX] = {0};
static uint16_t indexRX = 0;
static uint16_t indexRXHandle = 0;

typedef struct _header_msg_urt_t {
  
    uint8_t start_byte;
    uint8_t len_low;
    uint8_t len_high;
    uint8_t fcode;
    uint8_t len_reg;
    uint8_t type_data;
} header_msg_urt_t;

static bool cmpCRCModbus(uint8_t * nData, uint16_t nLength, uint16_t nCrcCmp);
static uint16_t calCRCModbus(uint8_t * nData, uint16_t nLength);
static void updateRegister(uint32_t nName, uint32_t nValue);
static uint16_t encrypt(void);

typedef float register_ihub_t;
static uint32_t regChanneliHub[NUMBER_CHANNEL][NUMBER_REG_CHANNEL];
static uint32_t regSensoriHub[NUMBER_CHANNEL_SENSOR][NUMBER_SENSOR_ONE_CHANNEL];
static const uint32_t regChannelBase[NUMBER_REG_CHANNEL] = {
		PHASE_A_VOL_CH1_REG, PHASE_B_VOL_CH1_REG, PHASE_C_VOL_CH1_REG, \
		PHASE_A_CUR_CH1_REG, PHASE_B_CUR_CH1_REG, PHASE_C_CUR_CH1_REG, ZERO_SEQUENCE_CH1_REG, \
		PHASE_A_COS_CH1_REG, PHASE_B_COS_CH1_REG, PHASE_C_COS_CH1_REG, \
		ENERGY_PA_CH1_REG, ENERGY_PRA_CH1_REG, ENERGY_PFR_CH1_REG, ENERGY_PRR_CH1_REG
};

static const uint32_t regMBA[NUMBER_REG_MBA] = {TEMP_A_MBA_REG, TEMP_B_MBA_REG, TEMP_C_MBA_REG};
static const uint32_t regMCCB[NUMBER_REG_MCCB] = {TEMP_A_MCCB_REG, TEMP_B_MCCB_REG, TEMP_C_MCCB_REG};
static uint32_t regMBAiHub[NUMBER_REG_MBA];
static uint32_t regMCCBiHub[NUMBER_REG_MCCB];
static const uint8_t ackPayload[LEN_ACK_PAYLOAD] = {0xAA, 0x0A, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x01, 0x43, 0x61, 0xE6, 0x66, 0xAD, 0x11, 0x55};
static bool flagURTHandle = FALSE;

static void Loop_Parse_Data_LCD(void * pData);

/********************************************************************
********** Xu ly cac su kien button & data cho UI LCD ***************
*********************************************************************/

/**
* @ URT7 Process msg
**/
static void Loop_Parse_Data_LCD(void * pData) {
		
    (void)pData;
    if(flagURTHandle) {
        flagURTHandle = FALSE;
        uint16_t indexHandle = 0;
        uint16_t indexRXBuffer = indexRX; // stored indexRX
        while(indexRXBuffer != indexRXHandle) {
            
            bufferRXHandle[indexHandle++] = bufferRX[indexRXHandle++];
            if(indexRXHandle >= LENGTH_BUF_RX) {
                
                indexRXHandle = 0;
            }
            if(indexHandle == LENGTH_BUF_RX) {
                break;
            }
        }
        for(uint16_t i = 0; i < indexHandle; i++) {
          
            if(bufferRXHandle[i] == START_BYTE) {
                header_msg_urt_t * msgURT = (header_msg_urt_t *)(&bufferRXHandle[i]);
                if(msgURT->fcode == FCODE_BYTE) {
                    uint16_t nLenghData = msgURT->len_low | (msgURT->len_high << 8);
                    uint16_t indexEndByte = nLenghData + 5; // index end byte 0x55
                    uint16_t crcCmp = (bufferRXHandle[indexEndByte - 1 + i] << 8) | bufferRXHandle[indexEndByte - 2 + i];
                    if(cmpCRCModbus(&bufferRXHandle[i], nLenghData + 3, crcCmp) \
                        && bufferRXHandle[indexEndByte + i] == END_BYTE) {
                        
                        uint16_t countRegister = bufferRXHandle[LEN_REG_INDEX + i];
                        uint8_t typeRegister = bufferRXHandle[TYPE_DATA_INDEX + i];
                        if(typeRegister == TYPE_FLOAT) {
                            for(uint16_t j = 0; j < countRegister; j++) {
                                
                                uint16_t index = i + START_DATA_INDEX + j*(sizeof(uint32_t) + LEN_REGISTER);
                                uint32_t nameRegister = (bufferRXHandle[index] << 16) | (bufferRXHandle[index + 1] << 8) | bufferRXHandle[index + 2];
                                uint32_t valueRegister = (bufferRXHandle[index + 3] << 24) | (bufferRXHandle[index + 4] << 16) | (bufferRXHandle[index + 5] << 8 )| bufferRXHandle[index + 6];
                                updateRegister(nameRegister, valueRegister);
                            }
                        }
                        sendDataURT1((uint8_t *)&ackPayload[0], LEN_ACK_PAYLOAD, 50);
                        if(sceneIndex >= CHANNEL_1_SCENE && sceneIndex <= MCCB_SCENE) {
                            
                            start_timer(1, drawSceneIndex, NULL); // Refresh LCD scene
                        }
                        i += nLenghData + 5;
                    }
                }
            } 
        }
        memset(bufferRXHandle, 0xFF, LENGTH_BUF_RX);
    }
}

/**
* @ Receiver data LCD
**/
void LCD_RX_URT(uint8_t nData) {
	
		bufferRX[indexRX++] = nData;
		if(indexRX >= LENGTH_BUF_RX) {
				
				indexRX = 0;
		}
    flagURTHandle = TRUE;
    cancel_timer(Loop_Parse_Data_LCD);
    start_timer(TIMEOUT_URT, Loop_Parse_Data_LCD, NULL);
}

/* Compase CRC Modbus */
static bool cmpCRCModbus(uint8_t * nData, uint16_t nLength, uint16_t nCrcCmp) {
  
    uint16_t calCrc = calCRCModbus(nData, nLength);
    if(calCrc == nCrcCmp)
        return true;
    else
        return false;
}

/* Calculate CRC Modbus */
static uint16_t calCRCModbus(uint8_t * nData, uint16_t nLength) {

    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < nLength; i++) {
        crc ^= nData[i];
        for (uint16_t j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

/**
* @ read register 9 channel
*/
uint32_t readRegChannel(uint8_t nChannel, uint32_t nIndexReg) {
	
		if(nChannel < NUMBER_CHANNEL && nIndexReg < NUMBER_REG_CHANNEL) {
				
				return regChanneliHub[nChannel][nIndexReg];
		}
		return DATA_REG_EMPTY;
}


/**
* @ read register MBA
*/
uint32_t readRegMBA(uint32_t nIndexReg) {
	
		if( nIndexReg < NUMBER_REG_MBA) {
				
				return regMBAiHub[nIndexReg];
		}
		return DATA_REG_EMPTY;
}

/**
* @ read register MCCB
*/
uint32_t readRegMCCB(uint32_t nIndexReg) {
	
		if(nIndexReg < NUMBER_REG_MCCB) {
				
				return regMCCBiHub[nIndexReg];
		}
		return DATA_REG_EMPTY;
}

/**
* @ read register 8 channel sensor temp
*/
uint32_t readRegSensor(uint8_t nChannel, uint32_t nIndexReg) {
	
		if(nChannel < (NUMBER_CHANNEL_SENSOR - 1) && nIndexReg < NUMBER_SENSOR_ONE_CHANNEL) {
				
				uint16_t address = nChannel * OFFSET_REG_SENSOR_CHANNEL;
        if (ntc_buff_data[address + 7] == 0 || ntc_buff_data[address + nIndexReg] == 0xEEEE) {
            return DATA_REG_EMPTY;
        }
        else {
            
            uint32_t result;
            float nData = ntc_buff_data[address + nIndexReg] / 10.0;
            memcpy(&result, &nData, sizeof(uint32_t));
            return result;
        }
		}
		return DATA_REG_EMPTY;
}

/**
* @ check data channel
**/
bool hasDataSelection(uint8_t nIndex) { // index selection in Menu Options Scene
	
		if(nIndex < (CHANNEL_1_INDEX + NUMBER_CHANNEL)) {
			
				for(uint8_t i = 0; i < NUMBER_REG_CHANNEL; i++) {
						
						if(regChanneliHub[nIndex][i] != DATA_REG_EMPTY)
								return TRUE;
				}
				return FALSE;
		} else if(nIndex == TEMP_SENSOR_INDEX) {
			
				for(uint8_t i = 0; i < NUMBER_CHANNEL_SENSOR; i++) {
					
						if(hasDataSensorChannel(i))
								return TRUE;
				}
				return FALSE;
		} else if(nIndex == MBA_INDEX) { // MBA
				for(uint8_t i = 0; i < NUMBER_REG_MBA; i++) {
						
						if(regMBAiHub[i] != DATA_REG_EMPTY)
								return TRUE;
				}
				return FALSE;
		} else if(nIndex == MCCB_INDEX) { // MCCB
				for(uint8_t i = 0; i < NUMBER_REG_MCCB; i++) {
						
						if(regMCCBiHub[i] != DATA_REG_EMPTY)
								return TRUE;
				}
				return FALSE;
		}
    return FALSE;
}

/**
* @ Query has data sensor temperature scene
**/
bool hasDataSensorChannel(uint8_t nChannel) {
	
    if(nChannel < NUMBER_CHANNEL_SENSOR - 1) {
        uint16_t address = nChannel * OFFSET_REG_SENSOR_CHANNEL;
        if (ntc_buff_data[address + 7] != 0 || nChannel == 7) {
            return TRUE;
        }
    }
    if(nChannel == NUMBER_CHANNEL_SENSOR - 1) { // RF Channel sensor
        
        if(index_map_rf_ID_from(0) != -1) {
          
            return TRUE;
        }
    }  
    return FALSE;
}

/**
* @ Update register
**/
static void updateRegister(uint32_t nName, uint32_t nValue) {
	
		if(nName >= PHASE_A_VOL_CH1_REG && \
				nName <= ENERGY_PRR_CH1_REG + (OFFSET_BASE_REG*(NUMBER_CHANNEL - 1))) {  // Data channel
				uint8_t nChannel = ((nName >> 12)&0x0F) - 1;
				for(uint8_t i = 0; i < NUMBER_REG_CHANNEL; i++) {
						uint32_t regCheck = regChannelBase[i] + OFFSET_BASE_REG*nChannel;
						if(regCheck == nName) {
                /*if (nName == 0x500F)
                    regChanneliHub[0][6] = nValue;
								else*/
                    regChanneliHub[nChannel][i] = nValue;
								return;
						}
				}
		} else if(nName >= TEMP_A_MBA_REG && nName <= TEMP_C_MBA_REG) {  // Data MBA
				
				for(uint8_t i = 0; i < NUMBER_REG_MBA; i++) {
						if(nName == regMBA[i]) {
								regMBAiHub[i] = nValue;
								return;
						}
				}
		}  else if(nName >= TEMP_A_MCCB_REG && nName <= TEMP_C_MCCB_REG) { // Data MCCB

				for(uint8_t i = 0; i < NUMBER_REG_MCCB; i++) {
						if(nName == regMCCB[i]) {
								regMCCBiHub[i] = nValue;
								return;
						}
				}
		} else if(nName >= TEMP_RTC_A_CH1_REG && \
					nName < (TEMP_RTC_A_CH1_REG + NUMBER_CHANNEL_SENSOR*OFFSET_REG_SENSOR_CHANNEL)) { // Data temperature 8 channel
				
				uint8_t nChannel = (nName - TEMP_RTC_A_CH1_REG)/OFFSET_REG_SENSOR_CHANNEL;
				uint8_t nIndex = (nName - TEMP_RTC_A_CH1_REG)%OFFSET_REG_SENSOR_CHANNEL;
				if(nChannel < NUMBER_CHANNEL_SENSOR && nIndex < NUMBER_SENSOR_ONE_CHANNEL) {
						regSensoriHub[nChannel][nIndex] = nValue;
				}
		} else if(nName == RESTORE_PASSWORD_REGISTER) {

				uint16_t encrypted = encrypt();
				uint8_t ackEncryptPayload[LEN_ACK_ENCRYPT_PAYLOAD];
				ackEncryptPayload[0] = 0xAA;
				ackEncryptPayload[1] = 0x01;
				ackEncryptPayload[2] = (uint8_t)(encrypted >> 8);
				ackEncryptPayload[3] = (uint8_t)encrypted;
				ackEncryptPayload[LEN_ACK_ENCRYPT_PAYLOAD - 1] = 0x55;
				sendDataURT1((uint8_t *)&ackEncryptPayload[0], LEN_ACK_ENCRYPT_PAYLOAD, 50);
		}
}

void resetRegisterLCD(void) {
	
		memset(&regChanneliHub[0], 0xFF, sizeof(regChanneliHub));
		memset(&regMBAiHub[0], 		 0xFF, sizeof(regMBAiHub));
		memset(&regMCCBiHub[0], 	 0xFF, sizeof(regMCCBiHub));
		memset(&regSensoriHub[0],  0xFF, sizeof(regSensoriHub));
}

/**
* @ Get password
**/
uint16_t encrypt(void) {

		uint32_t password = readTokenFlash(ADD_TOKEN(TOKEN_PASSWORD));
		uint8_t b1 = (password >> 24) & 0xFF;
    uint8_t b2 = (password >> 16) & 0xFF;
    uint8_t b3 = (password >> 8)  & 0xFF;
    uint8_t b4 = (password)       & 0xFF;

    uint16_t convert = b4 * 1000 + b3 * 100 + b2 * 10 + b1;
		return convert;
}
