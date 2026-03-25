#include "control_uart_rf.h"
#if(__MT856_RF_H != 10102022)
#error Sai file mt856_com485.h
#endif

#include "main.h"
#include "urt.h"
#include "gpio.h"
#include "flash.h"
#include "modbus_rtu.h"
#include "math.h"

#define A   10000
#define B   3950
#define C   0
#define D   273.15
#define E   (D+25.0)

static uint8_t Uart_rx_in = 0,Uart_rx_out =0,uart_idle_flag = 1;
static uint8_t rx_buf_rf[RX_BUFF_RF_SIZE];
static uint8_t rx_buf_rf_temp[RX_BUFF_RF_SIZE];
static uint16_t TempAlarm = 0;
static uint16_t DeltaTempAlarm = 0;
uint8_t rx_state_rf = 0;
uint8_t  timeout_rx_urt_rf = 0;
s_rf_data timeout_rf[RX_BUFF_RF_SIZE];

void RF_Rx_URT(uint8_t rx_byte)
{
		rx_buf_rf[Uart_rx_in] = rx_byte;
		if(++Uart_rx_in >= RX_BUFF_RF_SIZE)
		{
			Uart_rx_in = 0;
		}
		timeout_rx_urt_rf = 0;
}

void RF_device_timeout(void)
{
	  static uint32_t time_tick_1000ms;
		if((MID_GetTick() - time_tick_1000ms) > 1000) // 1000ms
		{
				 time_tick_1000ms = MID_GetTick();
			   uint16_t address = 0;
			   for(uint16_t i = 0 ; i < MAX_RF_SENSOR; i++)
			   {
						if(++timeout_rf[i].time_out >= save_data_config[TIMEOUT_RF_INDEX])
						{
							timeout_rf[i].time_out = 0;
							address = i*DATA_RF_FORMAT;
							rf_buff_data[address++] = 0xEEEE;
							rf_buff_data[address++] = 0xEEEE;
							rf_buff_data[address++] = 0xEEEE;
							rf_buff_data[address++] = 0xEEEE;
							rf_buff_data[address++] = 0xEEEE;
							rf_buff_data[address++] = 0;
							address++;
							address++;
//							rf_buff_data[address++] = 0;
//							rf_buff_data[address++] = 0;
						}
				 }
		}
}

void RF_Polling(void)
{
	  switch (rx_state_rf)
    {
        case 0:
            if (Uart_rx_in != Uart_rx_out)
            {
                rx_buf_rf_temp[Uart_rx_out] = rx_buf_rf[Uart_rx_out];
                Uart_rx_out++;
                if (Uart_rx_out >= RX_BUFF_RF_SIZE)
                {
                    Uart_rx_out = 0;
                }
                timeout_rx_urt_rf = 0;
								uart_idle_flag = 0;
            }
            else
            {
                if ((timeout_rx_urt_rf > 15) && (uart_idle_flag == 0))
                {
                    uart_idle_flag = 1;
                    rx_state_rf = 1;
                }
            }
            break;
//				case 1:
//					if(Uart_rx_out >= MAX_LENGTH_RF)
//					{
//						s_modbus_message_rf* mess = (s_modbus_message_rf*)rx_buf_rf_temp;
//						uint16_t crc_cal = CRC16_modbus(rx_buf_rf_temp,Uart_rx_out-2);
//						uint32_t rf_id = ((uint32_t)(mess->rf_id[0]) << 24) | ((uint32_t)(mess->rf_id[1]) << 16) | \
//									 ((uint32_t)(mess->rf_id[2]) << 8) | ((uint32_t)(mess->rf_id[3]));
//						if(crc_cal == ((uint16_t)(mess->crc_16_high << 8) | mess->crc_16_low))
//						{
//							if((mess->mess_type == SEND_DATA_TYPE) && (rf_id != REQUEST_RF_ID))
//							{

//								int8_t id = index_of_rf_ID(rf_id);
//								uint16_t address = 0;
//								if(id >= 0)
//								{	
//									/*FORMAT RF DATA - 8 address
//										- RF device type
//									  - Template // tem
//									  - Batery  // bat
//									  - humd  // rssi
//									  - alarm flag //0
//									  - conection // 1
//									  - 16byte ID high // package id
//									  - 16byte ID low // node id
//									*/
//									address = id*DATA_RF_FORMAT;
//									rf_buff_data[address++] = mess->data_type;
//									rf_buff_data[address++] = ((int16_t)(mess->temp_high)  << 8) | (int16_t)(mess->temp_low);									
//									rf_buff_data[address++] = ((int16_t)(mess->battery_high)  << 8) | (int16_t)(mess->battery_low);
//									if(mess->data_type == DEVICE_HUMD_TYPE)
//									{
//										rf_buff_data[address++] = ((int16_t)(mess->humd_high)  << 8) | (int16_t)(mess->humd_low);		
//									}
//									else
//									{
//										rf_buff_data[address++] = 0;
//									}
//									rf_buff_data[address++] = (int16_t)(mess->warnning_flag);
//									rf_buff_data[address++] = 0x01; // conection
//									rf_buff_data[address++] = (rf_id >> 16) & 0xFFFF;
//									rf_buff_data[address++] = (rf_id & 0xFFFF); 
//									timeout_rf[id].time_out = 0;
//								}
//							}
//						}
//					}
//					rx_state_rf = 2;
//					break;

        case 1 :
            if(Uart_rx_out >= MAX_LENGTH_RF_2) {
              
                /*FORMAT RF DATA - 8 address
										- RF device type
									  - Temp
									  - Batery
									  - RSSI
									  - 0
									  - 1 
									  - package id
									  - node id
									*/
                
                s_modbus_msg_rf* mess = (s_modbus_msg_rf*)rx_buf_rf_temp;
                float s_temp = 0, s_bat = 0, r_n = 0, vadc = 0;
                uint8_t crc = 0, crc_0 = 0, rssi = 0, pk_id = 0, nid = 0;
                crc_0 = mess->crc;
                for (int i = 0; i < 5; i++) {
                    crc += rx_buf_rf_temp[i];
                }
                if (crc_0 == crc) {
                    s_bat = (float)(mess->battery + 200) / 1000;
                    vadc = (s_bat / 4096) * (((mess->voltage_high)*256 + mess->voltage_low) * 4096 / 4000);
                    r_n = (s_bat - vadc) * 10000 / vadc;
                    s_temp = (1 / (logf(r_n / A) / (float)B + 1 / E) - D + (float)C) * pow(10, 1);
                    uint32_t rf_id =((uint32_t)(mess->package_id) << 16) | ((uint32_t)(mess->node_id));                
                    int8_t id = index_of_rf_ID(rf_id);
                    uint16_t address = 0;
                    if(id >= 0)
                    {	
                        address = id*DATA_RF_FORMAT;
                        rf_buff_data[address++] = 0;
                        if (s_temp <= 0) {
                            s_temp = 1;
                        }
                        rf_buff_data[address++] = s_temp;
                        rf_buff_data[address++] = s_bat * 10000;
                        rf_buff_data[address++] = mess->rssi;
                        uint16_t index_alarm = address;
                        if(rf_buff_data[index_alarm] == 0) {
                            if(s_temp >= TempAlarm) {
                              
                                rf_buff_data[index_alarm] = 1;
                            }
                        } else if(rf_buff_data[index_alarm] == 1) { // Alarm temperature
                            if((s_temp < (TempAlarm - DeltaTempAlarm)) && (TempAlarm > DeltaTempAlarm)) {
                              
                                rf_buff_data[index_alarm] = 0;
                            }
                        } else {
                            rf_buff_data[index_alarm] = 0;
                        }
                        address++;
                        rf_buff_data[address++] = 1;
                        rf_buff_data[address++] = mess->package_id;
                        rf_buff_data[address++] = mess->node_id;
                        timeout_rf[id].time_out = 0;
                    }
                }
            }
            rx_state_rf = 2;
            break;
				case 2:
					timeout_rx_urt_rf = 0;
				  Uart_rx_out = 0;
				  Uart_rx_in = 0;
				  rx_state_rf = 0;
					break;
				default:
					break;
			}
}
/******************************** USER CODE *****************************************/

void initTempAlarmRF(void) {
  
    TempAlarm = (parameterToken[TOKEN_TEMP_RF][0] << 8) | parameterToken[TOKEN_TEMP_RF][1];
    DeltaTempAlarm = (parameterToken[TOKEN_DELTA_RF][0] << 8) | parameterToken[TOKEN_DELTA_RF][1];
}

void reInitTempAlarmRF(void) {
  
    TempAlarm = (parameterToken[TOKEN_TEMP_RF][0] << 8) | parameterToken[TOKEN_TEMP_RF][1];
    DeltaTempAlarm = (parameterToken[TOKEN_DELTA_RF][0] << 8) | parameterToken[TOKEN_DELTA_RF][1];
}

void configTempRF(uint16_t nTemp) {
  
    TempAlarm = nTemp;
    parameterToken[TOKEN_TEMP_RF][0] = nTemp >> 8; // Temp high alarm
    parameterToken[TOKEN_TEMP_RF][1] = nTemp; // Temp low alarm
    writeTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
}

void configDeltaTempRF(uint16_t nDeltaTemp) {
  
    DeltaTempAlarm = nDeltaTemp;
    parameterToken[TOKEN_DELTA_RF][0] = nDeltaTemp >> 8; // delta high alarm
    parameterToken[TOKEN_DELTA_RF][1] = nDeltaTemp; // delta low alarm
    writeTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
}

