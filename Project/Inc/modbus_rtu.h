#ifndef __MODBUS_RTU_H
#define __MODBUS_RTU_H 11102022

#include "main.h"

static const uint16_t wCRCTable[] = 
{
0X0000, 0XC0C1, 0XC181, 0X0140, 0XC301, 0X03C0, 0X0280, 0XC241,
0XC601, 0X06C0, 0X0780, 0XC741, 0X0500, 0XC5C1, 0XC481, 0X0440,
0XCC01, 0X0CC0, 0X0D80, 0XCD41, 0X0F00, 0XCFC1, 0XCE81, 0X0E40,
0X0A00, 0XCAC1, 0XCB81, 0X0B40, 0XC901, 0X09C0, 0X0880, 0XC841,
0XD801, 0X18C0, 0X1980, 0XD941, 0X1B00, 0XDBC1, 0XDA81, 0X1A40,
0X1E00, 0XDEC1, 0XDF81, 0X1F40, 0XDD01, 0X1DC0, 0X1C80, 0XDC41,
0X1400, 0XD4C1, 0XD581, 0X1540, 0XD701, 0X17C0, 0X1680, 0XD641,
0XD201, 0X12C0, 0X1380, 0XD341, 0X1100, 0XD1C1, 0XD081, 0X1040,
0XF001, 0X30C0, 0X3180, 0XF141, 0X3300, 0XF3C1, 0XF281, 0X3240,
0X3600, 0XF6C1, 0XF781, 0X3740, 0XF501, 0X35C0, 0X3480, 0XF441,
0X3C00, 0XFCC1, 0XFD81, 0X3D40, 0XFF01, 0X3FC0, 0X3E80, 0XFE41,
0XFA01, 0X3AC0, 0X3B80, 0XFB41, 0X3900, 0XF9C1, 0XF881, 0X3840,
0X2800, 0XE8C1, 0XE981, 0X2940, 0XEB01, 0X2BC0, 0X2A80, 0XEA41,
0XEE01, 0X2EC0, 0X2F80, 0XEF41, 0X2D00, 0XEDC1, 0XEC81, 0X2C40,
0XE401, 0X24C0, 0X2580, 0XE541, 0X2700, 0XE7C1, 0XE681, 0X2640,
0X2200, 0XE2C1, 0XE381, 0X2340, 0XE101, 0X21C0, 0X2080, 0XE041,
0XA001, 0X60C0, 0X6180, 0XA141, 0X6300, 0XA3C1, 0XA281, 0X6240,
0X6600, 0XA6C1, 0XA781, 0X6740, 0XA501, 0X65C0, 0X6480, 0XA441,
0X6C00, 0XACC1, 0XAD81, 0X6D40, 0XAF01, 0X6FC0, 0X6E80, 0XAE41,
0XAA01, 0X6AC0, 0X6B80, 0XAB41, 0X6900, 0XA9C1, 0XA881, 0X6840,
0X7800, 0XB8C1, 0XB981, 0X7940, 0XBB01, 0X7BC0, 0X7A80, 0XBA41,
0XBE01, 0X7EC0, 0X7F80, 0XBF41, 0X7D00, 0XBDC1, 0XBC81, 0X7C40,
0XB401, 0X74C0, 0X7580, 0XB541, 0X7700, 0XB7C1, 0XB681, 0X7640,
0X7200, 0XB2C1, 0XB381, 0X7340, 0XB101, 0X71C0, 0X7080, 0XB041,
0X5000, 0X90C1, 0X9181, 0X5140, 0X9301, 0X53C0, 0X5280, 0X9241,
0X9601, 0X56C0, 0X5780, 0X9741, 0X5500, 0X95C1, 0X9481, 0X5440,
0X9C01, 0X5CC0, 0X5D80, 0X9D41, 0X5F00, 0X9FC1, 0X9E81, 0X5E40,
0X5A00, 0X9AC1, 0X9B81, 0X5B40, 0X9901, 0X59C0, 0X5880, 0X9841,
0X8801, 0X48C0, 0X4980, 0X8941, 0X4B00, 0X8BC1, 0X8A81, 0X4A40,
0X4E00, 0X8EC1, 0X8F81, 0X4F40, 0X8D01, 0X4DC0, 0X4C80, 0X8C41,
0X4400, 0X84C1, 0X8581, 0X4540, 0X8701, 0X47C0, 0X4680, 0X8641,
0X8201, 0X42C0, 0X4380, 0X8341, 0X4100, 0X81C1, 0X8081, 0X4040, 
};

#define MAX_FUNCTIONS   						44
#define MAX_INPUT   	  						6   // NhatTV fix 3 -> 6
#define MAX_OUTPUT   	  						4   // NhatTV add 060825
#define MAX_SLAVE_ID   							255
#define SLAVE_ID_REGISTER  					0x4154
#define MAX_NTC_SENSOR  						8
#define MAX_RF_SENSOR   						32
#define MAX_FI_SENSOR   						9
#define MAX_MAPPING_SENSOR   				(MAX_RF_SENSOR + MAX_FI_SENSOR)
#define INPUT_OFFSET_ADD   					0
#define OUTPUT_OFFSET_ADD           0
#define DATA_NTC_FORMAT  						8
#define DATA_RF_FORMAT   					  8

#define TIMEOUT_TSU01_REGISTER         0x8000
#define MAX_SLAVE_REQUEST_REGISTER     0x8001

#define FUNC_READ_INPUT      			     0x02   // doc gia tri dau vao input
#define FUNC_READ_RF_DATA     	       0x03   // doc gia tri rf
#define FUNC_READ_NTC_DATA  			     0x04   // doc gia tri nhiet do 
#define FUNC_MAPPING_RF_ID   		       0x05   // mapping dia chi cua RF
#define FUNC_WRITE_SALVE_ID    		     0x06   //
#define FUNC_READ_SLAVE_DATA    		   0x07   //
#define FUNC_WRITE_OUTPUT      			   0x08
#define FUNC_READ_OUTPUT      			   0x09
#define FUNC_COMMON         			     0x2B   // 
#define SUB_FUNTION_READ_SLAVE_ID      0x0E
#define SUB_FUNTION_OTA_UPDATE    		 0x0A
#define SUB_FUNTION_READ_MAPPING_ID    0x0B
#define SUB_FUNTION_READ_TIMEOUT       0x0C
#define SUB_FUNTION_WRITE_TIMEOUT      0x0D
#define SUB_FUNTION_CLEAR_ALL_MAPPING_ID      (uint8_t)0x0E
#define SUB_FUNTION_WRITE_CALIB               (uint8_t)0x0F
#define SUB_FUNTION_READ_CALIB               (uint8_t)0x10
typedef struct
{
	uint8_t slave_id;
	uint8_t func_type;
	uint8_t data_address_high;
	uint8_t data_address_low;
	uint8_t data_length_high;
	uint8_t data_length_low;
	uint8_t crc_16_low;
	uint8_t crc_16_high;
}s_modbus_message_rs485;

typedef struct
{
	uint8_t data_type;
	uint8_t mess_type;
	uint8_t rf_id[4];
	uint8_t lenth;
	uint8_t temp_high;
	uint8_t temp_low;
	uint8_t battery_high;
	uint8_t battery_low;
	uint8_t warnning_flag;
	uint8_t humd_high;
	uint8_t humd_low;
	uint8_t nouse[9];
  uint8_t crc_16_high;
	uint8_t crc_16_low;
}s_modbus_message_rf;

typedef struct _s_modbus_msg_rf {
  
    uint8_t package_id;
    uint8_t node_id;
    uint8_t voltage_high;
    uint8_t voltage_low;
    uint8_t battery;
    uint8_t crc;
    uint8_t rssi;
} s_modbus_msg_rf;


typedef struct
{
	uint16_t status;
	uint16_t time_out;
}s_rf_data;

typedef struct
{
	void (*f_cb)(s_modbus_message_rs485*);
}s_callback_function;



void modbus_rtu_init(void);

extern int16_t ntc_buff_data[MAX_NTC_SENSOR*DATA_NTC_FORMAT];
extern int16_t rf_buff_data[MAX_MAPPING_SENSOR*DATA_RF_FORMAT];

extern s_callback_function call_back[MAX_FUNCTIONS];
uint16_t CRC16_modbus (const uint8_t *nData, uint16_t wLength);
int8_t index_of_rf_ID(uint32_t address);
int8_t index_map_rf_ID_from(uint8_t nIndex);
int8_t index_map_rf_ID_from_reverse(uint8_t nIndex);
void fwd_data(uint8_t* mess,uint8_t length,uint8_t port);
void check_all_conection(void);
void RF_data_init(void);
#endif
