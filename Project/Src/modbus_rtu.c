#include "modbus_rtu.h"
#if(__MODBUS_RTU_H != 11102022)
#error Sai file modbus_rtu.h
#endif

#include "gpio.h"
#include "urt.h"
#include "flash.h"
#include "control_uart_rs485.h"
#include "control_urt.h"
#include "button.h"
#define DATA_OUT_ADDR_BASE                0x0400
#define BYTE_IN_1S_9600                   1250

int16_t ntc_buff_data[MAX_NTC_SENSOR*DATA_NTC_FORMAT];
int16_t rf_buff_data[MAX_MAPPING_SENSOR*DATA_RF_FORMAT];

s_callback_function call_back[MAX_FUNCTIONS];

extern uint16_t blink_led_time;

void RF_data_init(void)
{
	 uint16_t address = 0;
	 uint32_t rf_id = 0;
	 for(uint16_t i = 0 ; i < MAX_MAPPING_SENSOR; i++)
	 {
				rf_id = rf_id_mapping[i];
				address = i*DATA_RF_FORMAT;
				rf_buff_data[address++] = 0xEEEE;
				rf_buff_data[address++] = 0xEEEE;
				rf_buff_data[address++] = 0xEEEE;
				rf_buff_data[address++] = 0xEEEE;
				rf_buff_data[address++] = 0xEEEE;
				rf_buff_data[address++] = 0;
				rf_buff_data[address++] = (rf_id >> 16) & 0xFFFF;
				rf_buff_data[address++] = (rf_id & 0xFFFF); 
	 }
}

uint16_t CRC16_modbus (const uint8_t *nData, uint16_t wLength)
{
	uint8_t nTemp;
	uint16_t wCRCWord = 0xFFFF;

	while (wLength--)
	{
		nTemp = *nData++ ^ wCRCWord;
		wCRCWord >>= 8;
		wCRCWord ^= wCRCTable[nTemp];
	}
	return wCRCWord;
}

//

// Ham doc du lieu data input
static void read_data_in_out_put(s_modbus_message_rs485* mess)
{
	uint8_t buff[6];
	uint8_t index = 0;
	uint8_t input_data;
	uint16_t crc_cal = 0;
	uint16_t data_length = (uint16_t)(mess->data_length_high <<8) | mess->data_length_low;
	uint16_t data_address = (uint16_t)(mess->data_address_high <<8) | mess->data_address_low;
	if((data_length + data_address) <= MAX_INPUT)
	{ // Read data input
		buff[index++] = mess->slave_id;
		buff[index++] = mess->func_type;
		buff[index++] = data_length/8 + 1;
		input_data = (DATA_IN6_PIN << 5) | (DATA_IN5_PIN << 4) | (DATA_IN4_PIN << 3) | (DATA_IN3_PIN << 2) | (DATA_IN2_PIN << 1) | (DATA_IN1_PIN);
		buff[index++] = (input_data >> (data_address-INPUT_OFFSET_ADD)) & (~(uint8_t)(1<<data_length));
		crc_cal = CRC16_modbus(buff,index);
		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
		buff[index++]= (uint8_t)(crc_cal>>8);
	} else if((data_length + data_address) <= (MAX_OUTPUT + DATA_OUT_ADDR_BASE) && \
          data_address >= DATA_OUT_ADDR_BASE && \
                  data_address < (DATA_OUT_ADDR_BASE + 4))
	{ // Read data output
		buff[index++] = mess->slave_id;
		buff[index++] = mess->func_type;
		buff[index++] = 1 + data_length/8;
    uint8_t ouput_data = (DATA_OUT4_PIN << 3) | (DATA_OUT3_PIN << 2) | (DATA_OUT2_PIN << 1) | (DATA_OUT1_PIN);
		buff[index++] = (ouput_data >> (data_address - DATA_OUT_ADDR_BASE)) & (~(uint8_t)(1 << data_length));
    crc_cal = CRC16_modbus(buff,index);
		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
		buff[index++]= (uint8_t)(crc_cal>>8);
  }
	sendDataURT1(buff, index, 100);
}

// ham doc gia tri NTC
static void read_ntc_data(s_modbus_message_rs485* mess)
{
	uint8_t buff[MAX_NTC_SENSOR*DATA_NTC_FORMAT*2+5];
	uint32_t timeout = 0;
	uint16_t index = 0;
	uint16_t crc_cal = 0;
	uint16_t data_length = (uint16_t)(mess->data_length_high <<8) | mess->data_length_low;
	uint16_t data_address = (uint16_t)(mess->data_address_high <<8) | mess->data_address_low;
	if(((data_length + data_address) <= (MAX_NTC_SENSOR*DATA_NTC_FORMAT)) && (data_length > 0))
	{
		buff[index++] = mess->slave_id;
		buff[index++] = mess->func_type;
		buff[index++] = data_length*2;
		for(uint16_t i = 0; i < data_length;i++)
		{
			  buff[index++] = (uint8_t)(ntc_buff_data[data_address+i] >> 8);
			  buff[index++] = (uint8_t)(ntc_buff_data[data_address+i] & 0xFF);
		}
		crc_cal = CRC16_modbus(buff,index);
		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
		buff[index++]= (uint8_t)(crc_cal>>8);
	}
	timeout = (index * BYTE_IN_1S_9600)/1000;
	sendDataURT1(buff, index, timeout);
}

// ham doc trang thai cua cac cam bien co dang dc ket noi hay khong
static void read_rf_data(s_modbus_message_rs485* mess)
{
	uint8_t buff[MAX_MAPPING_SENSOR*DATA_RF_FORMAT*2+5];
	uint32_t timeout = 0;
	uint16_t index = 0;
	uint16_t crc_cal = 0;
	uint16_t data_length = (uint16_t)(mess->data_length_high <<8) | mess->data_length_low;
	uint16_t data_address = (uint16_t)(mess->data_address_high <<8) | mess->data_address_low;
	if(((data_length + data_address) <= (MAX_MAPPING_SENSOR*DATA_RF_FORMAT)) && (data_length > 0))
	{
		buff[index++] = mess->slave_id;
		buff[index++] = mess->func_type;
		buff[index++] = data_length*2;
		for(uint16_t i = 0; i < data_length;i++)
		{
				buff[index++] = (uint8_t)(rf_buff_data[data_address+i] >> 8);
				buff[index++] = (uint8_t)(rf_buff_data[data_address+i] & 0xFF);
		}
		crc_cal = CRC16_modbus(buff,index);
		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
		buff[index++]= (uint8_t)(crc_cal>>8);
	}
	timeout = (index * BYTE_IN_1S_9600)/1000;
	sendDataURT1(buff, index, timeout);
	
}

static void read_slave_id(s_modbus_message_rs485* mess)
{
	uint8_t buff[256];
	uint8_t index = 0;
	uint16_t crc_cal = 0;
	if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_READ_SLAVE_ID) && (mess->data_address_low == 0x01) && (mess->data_length_high == 0x00))
	{
		buff[index++] = 0xFF;
		buff[index++] = FUNC_COMMON;
		buff[index++] = SUB_FUNTION_READ_SLAVE_ID;
		buff[index++] = slave_ID;
		crc_cal = CRC16_modbus(buff,index);
		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
		buff[index++]= (uint8_t)(crc_cal>>8);
		sendDataURT1(buff, index, 100);
	}
	else if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_OTA_UPDATE) && (mess->data_address_low == 0x01) && (mess->data_length_high == 0x00))
	{
		ota_flag = 1;
		FLASH_save_ota_flag();
		buff[index++] = 0xFF;
		buff[index++] = FUNC_COMMON;
		buff[index++] = SUB_FUNTION_OTA_UPDATE;
		buff[index++] = ota_flag;
		crc_cal = CRC16_modbus(buff,index);
		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
		buff[index++]= (uint8_t)(crc_cal>>8);
		sendDataURT1(buff, index, 50);
		MID_Delay(5);
		MID_MEM_WarmResettoISP();
	}
	else if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_READ_MAPPING_ID) && (mess->data_address_low == 0x01) && (mess->data_length_high == 0x00))
	{
		
		slave_ID = *((uint8_t*)(DEV_SAVE_ADDR));
		for(uint8_t i = 0; i < MAX_MAPPING_SENSOR; i++)
		{
			rf_id_mapping[i] = *((uint32_t*)(ADD_RF_MAPPING + i*4));
			buff[index++] = (uint8_t)((rf_id_mapping[i] >> 24) & 0xFF);
			buff[index++] = (uint8_t)((rf_id_mapping[i] >> 16) & 0xFF);
			buff[index++] = (uint8_t)((rf_id_mapping[i] >> 8) & 0xFF);
			buff[index++] = (uint8_t)((rf_id_mapping[i] >> 0) & 0xFF);
		}
		crc_cal = CRC16_modbus(buff,index);
		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
		buff[index++]= (uint8_t)(crc_cal>>8);
		sendDataURT1(buff, index, 300);
		MID_Delay(5);
	}
	else if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_CLEAR_ALL_MAPPING_ID) && (mess->data_address_low == 0x01) && (mess->data_length_high == 0x01))
	{
		
		for(uint8_t i = 0; i < MAX_MAPPING_SENSOR; i++)
		{
			rf_id_mapping[i]  = 0;
		}
    FLASH_save_mapping_ID();
	}
	else if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_READ_TIMEOUT) && (mess->data_address_low == 0x01) && (mess->data_length_high == 0x00))
	{
		if(mess->data_length_low <= 4)
		{
			save_data_config[mess->data_length_low] = *((int32_t*)(ADD_TIMEOUT + mess->data_length_low*4));
			buff[index++] = 0xFF;
			buff[index++] = FUNC_COMMON;
			buff[index++] = SUB_FUNTION_READ_TIMEOUT;
			buff[index++] = (uint8_t)(save_data_config[mess->data_length_low] >> 8);
			buff[index++] = (uint8_t)(save_data_config[mess->data_length_low] & 0xFF);
			crc_cal = CRC16_modbus(buff,index);
			buff[index++]= (uint8_t)(crc_cal & 0x0FF);
			buff[index++]= (uint8_t)(crc_cal>>8);
			sendDataURT1(buff, index, 100);
			MID_Delay(5);
		}
	}
	else if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_WRITE_TIMEOUT))
	{
		if(mess->data_length_low <= 4)
		{
			save_data_config[mess->data_length_low] = (((int16_t)mess->data_address_low << 8)) | mess->data_length_high;
			if(mess->data_address_low == 0xFF)
			{
				save_data_config[mess->data_length_low] = save_data_config[mess->data_length_low] | 0xFFFF0000;
			}
			FLASH_save_timeout();
			save_data_config[mess->data_length_low] = *((int32_t*)(ADD_TIMEOUT + mess->data_length_low*4));
			buff[index++] = 0xFF;
			buff[index++] = FUNC_COMMON;
			buff[index++] = SUB_FUNTION_WRITE_TIMEOUT;
			buff[index++] = (uint8_t)((save_data_config[mess->data_length_low] >> 8) & 0xFF);
			buff[index++] = (uint8_t)(save_data_config[mess->data_length_low] & 0xFF);
			crc_cal = CRC16_modbus(buff,index);
			buff[index++]= (uint8_t)(crc_cal & 0x0FF);
			buff[index++]= (uint8_t)(crc_cal>>8);
			sendDataURT1(buff, index, 100);
			MID_Delay(5);
		}
	}
	else if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_WRITE_CALIB))
	{
		if(mess->data_length_low <= MAX_SENSOR_CALIB)
		{
			sensor_calib_config[mess->data_length_low] = (((int16_t)mess->data_address_low << 8)) | mess->data_length_high;
			if(mess->data_address_low == 0xFF)
			{
				sensor_calib_config[mess->data_length_low] = sensor_calib_config[mess->data_length_low] | 0xFFFF0000;
			}
			FLASH_save_sensor_calib();
			
			sensor_calib_config[mess->data_length_low] = *((int32_t*)(ADD_SENSOR_TYPE + mess->data_length_low*4));
			buff[index++] = 0xFF;
			buff[index++] = FUNC_COMMON;
			buff[index++] = SUB_FUNTION_WRITE_CALIB;
			buff[index++] = (uint8_t)((sensor_calib_config[mess->data_length_low] >> 8) & 0xFF);
			buff[index++] = (uint8_t)(sensor_calib_config[mess->data_length_low] & 0xFF);
			crc_cal = CRC16_modbus(buff,index);
			buff[index++]= (uint8_t)(crc_cal & 0x0FF);
			buff[index++]= (uint8_t)(crc_cal>>8);
			sendDataURT1(buff, index, 100);
			MID_Delay(5);
		}
	}
	else if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_READ_CALIB))
	{
		if(mess->data_length_low <= MAX_SENSOR_CALIB)
		{		
			sensor_calib_config[mess->data_length_low] = *((int32_t*)(ADD_SENSOR_TYPE + mess->data_length_low*4));
			buff[index++] = 0xFF;
			buff[index++] = FUNC_COMMON;
			buff[index++] = SUB_FUNTION_READ_CALIB;
			buff[index++] = (uint8_t)((sensor_calib_config[mess->data_length_low] >> 8) & 0xFF);
			buff[index++] = (uint8_t)(sensor_calib_config[mess->data_length_low] & 0xFF);
			crc_cal = CRC16_modbus(buff,index);
			buff[index++]= (uint8_t)(crc_cal & 0x0FF);
			buff[index++]= (uint8_t)(crc_cal>>8);
			sendDataURT1(buff, index, 100);
			MID_Delay(5);
		}
	}
}

static void write_devices_ID(s_modbus_message_rs485* mess)
{
	uint8_t buff[8];
	uint8_t index = 0;
	uint16_t crc_cal = 0;
	uint16_t data_id = (uint16_t)(mess->data_length_high <<8) | mess->data_length_low;
	uint16_t data_address = (uint16_t)(mess->data_address_high <<8) | mess->data_address_low;
	if((data_id < MAX_SLAVE_ID) && (data_address  == SLAVE_ID_REGISTER))
	{
      slave_ID = data_id;
      FLASH_save_slave_ID();
      buff[index++] = (uint8_t)(*((uint8_t*)(DEV_SAVE_ADDR)));
      buff[index++] = mess->func_type;
      buff[index++] = mess->data_address_high;
      buff[index++] = mess->data_address_low;
      buff[index++] = mess->data_length_high;
      buff[index++] = mess->data_length_low;
      crc_cal = CRC16_modbus(buff,index);
      buff[index++]= (uint8_t)(crc_cal & 0x0FF);
      buff[index++]= (uint8_t)(crc_cal>>8);
	} else if ((data_address == TIMEOUT_TSU01_REGISTER || data_address == MAX_SLAVE_REQUEST_REGISTER)\
              && data_id <= 255 && data_id > 0) {
      if (data_address == TIMEOUT_TSU01_REGISTER) {
        
          parameterToken[TOKEN_TIMEOUT_TSU01][0] = data_id; // Temp low alarm
          writeTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
          updateCounterTimeOutTSU01();
      } else if (data_address == MAX_SLAVE_REQUEST_REGISTER) {
          
          parameterToken[TOKEN_MAX_SLAVE_REQUEST][0] = data_id; // Temp low alarm
          writeTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
          updateMaxSlaveRequest();
      }
      buff[index++] = (uint8_t)(*((uint8_t*)(DEV_SAVE_ADDR)));
      buff[index++] = mess->func_type;
      buff[index++] = mess->data_address_high;
      buff[index++] = mess->data_address_low;
      buff[index++] = mess->data_length_high;
      buff[index++] = mess->data_length_low;
      crc_cal = CRC16_modbus(buff,index);
      buff[index++]= (uint8_t)(crc_cal & 0x0FF);
      buff[index++]= (uint8_t)(crc_cal>>8);
      
  }
	sendDataURT1(buff, index, 100);
}

static int write_data_output(s_modbus_message_rs485* mess)
{
    int result = -1;
    uint8_t buff[8];
    uint8_t index = 0;
    uint16_t crc_cal = 0;
    uint16_t data_control = (uint16_t)(mess->data_length_high <<8) | mess->data_length_low;
    uint16_t data_address = (uint16_t)(mess->data_address_high <<8) | mess->data_address_low;
    switch(data_address)
    {
        case DATA_OUT_ADDR_BASE :
          if(data_control == 0xFF00) {
              
              DATA_OUT1_PIN = 1;
              result = 0;
          } else if(data_control == 0){
              
              DATA_OUT1_PIN = 0;
            result = 0;
          }
        break;
        
        case (DATA_OUT_ADDR_BASE + 1) :
          if(data_control == 0xFF00) {
              
              DATA_OUT2_PIN = 1;
            result = 0;
          } else if(data_control == 0){
              
              DATA_OUT2_PIN = 0;
            result = 0;
          }
        break;
        
        case (DATA_OUT_ADDR_BASE + 2) :
          if(data_control == 0xFF00) {
              
              DATA_OUT3_PIN = 1;
            result = 0;
          } else if(data_control == 0){
              
              DATA_OUT3_PIN = 0;
            result = 0;
          }
        break ;
          
        case (DATA_OUT_ADDR_BASE + 3) :
          if(data_control == 0xFF00) {
              
              DATA_OUT4_PIN = 1;
            result = 0;
          } else if(data_control == 0) {
              
              DATA_OUT4_PIN = 0;
            result = 0;
          }
        break;
        
        default :
          
        break;
    }
    if(result == 0) {
        sendDataURT1((uint8_t *)mess, sizeof(s_modbus_message_rs485), 100);
    }
    return result;
}

static void mapping_RF_id(s_modbus_message_rs485* mess)
{
  if(write_data_output(mess) == 0)
    return;
	uint8_t buff[MAX_RF_SENSOR*2+5];
	uint8_t mapping_id = mess->slave_id;
	uint8_t index = 0;
	uint16_t crc_cal = 0;
	uint32_t rf_id = ((uint32_t)(mess->data_address_high) << 24) | ((uint32_t)(mess->data_address_low) << 16) | \
									 ((uint32_t)(mess->data_length_high) << 8) | ((uint32_t)(mess->data_length_low));
	uint32_t new_mapping_id = 0;
	if(mapping_id < MAX_MAPPING_SENSOR)
	{
		int8_t id = index_of_rf_ID(rf_id);
		if(id >= 0)
		{
			rf_id_mapping[id] = 0;
		}
		
		rf_id_mapping[mapping_id] = rf_id;
		FLASH_save_mapping_ID();
		buff[index++] = mapping_id;
		buff[index++] = mess->func_type;
		
		new_mapping_id = *((uint32_t*)(ADD_RF_MAPPING + (mapping_id)*4));
		
		buff[index++] = (uint8_t)((new_mapping_id >> 24) & 0xFF);
		buff[index++] = (uint8_t)((new_mapping_id >> 16) & 0xFF);
		buff[index++] = (uint8_t)((new_mapping_id >> 8) & 0xFF);
		buff[index++] = (uint8_t)(new_mapping_id & 0xFF);
		crc_cal = CRC16_modbus(buff,index);
		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
		buff[index++]= (uint8_t)(crc_cal>>8);
	}
	sendDataURT1(buff, index, 100);	
}

static void read_slave_data(s_modbus_message_rs485* mess)
{
//	uint8_t buff[6];
//	uint8_t index = 0;
//	uint16_t crc_cal = 0;
//	if((mess->slave_id == 0xFF) && (mess->data_address_high == SUB_FUNTION_OTA_UPDATE) && (mess->data_address_low == 0x01) && (mess->data_length_high == 0x00))
//	{
//		buff[index++] = mess->slave_id;
//		buff[index++] = FUNC_OTA_UPDATE;
//		buff[index++] = SUB_FUNTION_READ_SLAVE_ID;
//		ota_flag = 1;
//		FLASH_save_ota_flag();
//		buff[index++] = 0x41;
//		crc_cal = CRC16_modbus(buff,index);
//		buff[index++]= (uint8_t)(crc_cal & 0x0FF);
//		buff[index++]= (uint8_t)(crc_cal>>8);
//		RS485_DIR_PIN = 1;
//		MID_URT_Transmit(&mURT1, buff, index, 300);
//		RS485_DIR_PIN = 0;
//		//reset to ISP
//		MID_MEM_WarmResettoISP();
//	}	
}

void modbus_rtu_init(void)
{
	call_back[FUNC_READ_NTC_DATA].f_cb = read_ntc_data;
	call_back[FUNC_READ_INPUT].f_cb = read_data_in_out_put;
	call_back[FUNC_READ_RF_DATA].f_cb = read_rf_data;
	call_back[FUNC_WRITE_SALVE_ID].f_cb = write_devices_ID;
	call_back[FUNC_COMMON].f_cb = read_slave_id;
	call_back[FUNC_MAPPING_RF_ID].f_cb = mapping_RF_id;
	call_back[FUNC_READ_SLAVE_DATA].f_cb = read_slave_data;
//  call_back[FUNC_WRITE_OUTPUT].f_cb = write_data_output;
//  call_back[FUNC_READ_OUTPUT].f_cb = read_data_output;
	//call_back[FUNC_OTA_UPDATE].f_cb = do_ota_update;                                                                                                                          
}

int8_t index_of_rf_ID(uint32_t address)
{
		for(uint8_t i =0 ;i < MAX_MAPPING_SENSOR; i++)
	  {
			if(rf_id_mapping[i] == address)
			{
				return i;
			}
		}
	 return -1;
}

int8_t index_map_rf_ID_from(uint8_t nIndex) {
  
    for(int8_t i = nIndex ;i < MAX_MAPPING_SENSOR; i++) {
        uint16_t address = i * DATA_RF_FORMAT;
        if(rf_id_mapping[i] != 0 && rf_id_mapping[i] != 0xFFFFFFFF && (uint16_t)rf_buff_data[address] != 0xEEEE) {
            return i;
        }
    }
    for(int8_t i = 0 ;i < nIndex; i++) {
        uint16_t address = i * DATA_RF_FORMAT;
        if(rf_id_mapping[i] != 0 && rf_id_mapping[i] != 0xFFFFFFFF && (uint16_t)rf_buff_data[address] != 0xEEEE) {
            return i;
        }
    }
    return -1;
}

int8_t index_map_rf_ID_from_reverse(uint8_t nIndex) {
  
    for(int8_t i = nIndex ;i >= 0; i--) {
        uint16_t address = i * DATA_RF_FORMAT;
        if(rf_id_mapping[i] != 0 && rf_id_mapping[i] != 0xFFFFFFFF && (uint16_t)rf_buff_data[address] != 0xEEEE) {
            return i;
        }
    }
    for(int8_t i = MAX_MAPPING_SENSOR - 1 ;i > nIndex; i--) {
        uint16_t address = i * DATA_RF_FORMAT;
        if(rf_id_mapping[i] != 0 && rf_id_mapping[i] != 0xFFFFFFFF && (uint16_t)rf_buff_data[address] != 0xEEEE) {
            return i;
        }
    }
    return -1;
}

void fwd_data(uint8_t* mess,uint8_t length,uint8_t port)
{
	uint8_t buff[256];
	uint8_t index = 0;
  uint32_t timeout;
	buff[index++] = 0x46;
	buff[index++] = 0x57;
	buff[index++] = 0x44;
  buff[index++] = port;
	buff[index++] = length;
	for(uint8_t i = 0; i < length; i++)
	{
		buff[index++] = mess[i];
	}
	timeout = (index * BYTE_IN_1S_9600)/1000;
	sendDataURT_Core(buff, index, timeout);
}

void check_all_conection(void)
{
	  static uint32_t time_tick_1000ms;
	  uint8_t flag_conection = 0;
		if((MID_GetTick() - time_tick_1000ms) > 1000) // 1000ms
		{
        time_tick_1000ms = MID_GetTick();
        for(uint32_t i = 0 ; i < MAX_NTC_SENSOR; i++)
        {
          if(ntc_buff_data[i*DATA_NTC_FORMAT + 7] == 1)
          {
            flag_conection = 1;
          }
        }

        for(uint32_t i = 0 ; i < MAX_MAPPING_SENSOR; i++)
        {
          if(rf_buff_data[i*DATA_RF_FORMAT + 5] == 1)
          {
            flag_conection = 1;
          }
        }
        if(flag_conection == 0)
        {
          blink_led_time = 300;
        }
        else
        {
          blink_led_time = 1000;
        }
    }
}

