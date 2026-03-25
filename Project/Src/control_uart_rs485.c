#include "control_uart_rs485.h"
#if(__MT856_COM485_H != 10102022)
#error Sai file mt856_com485.h
#endif

#define HEADER_MB_CONFIG_TEMP_RF        0xF0
#define CMD_WRITE_MB_CONFIG_TEMP_RF     0x06 // cmd write register
#define REG_TEMP_ALARM_RF               0x0001
#define REG_DELTA_TEMP_ALARM_RF         0x0002

#include "main.h"
#include "urt.h"
#include "gpio.h"
#include "flash.h"
#include "modbus_rtu.h"
#include "control_uart_rf.h"
#include "control_uart_fw.h"

static uint16_t Uart_rx_in = 0,Uart_rx_out =0,uart_idle_flag = 1;
static uint8_t rx_buf_485[RX_BUFF_485_SIZE];
static uint8_t rx_buf_485_temp[RX_BUFF_485_SIZE];
uint8_t rx_state_485 = 0;
uint8_t rx_in_idx_485 = 0;
uint8_t  timeout_rx_urt_485 = 0;
uint8_t fwd_mode = 0;
uint8_t fwd_485_mode = 0;

void RS485_Rx_URT(uint8_t rx_byte)
{
		rx_buf_485[Uart_rx_in] = rx_byte;
		if(++Uart_rx_in >= RX_BUFF_485_SIZE)
		{
			Uart_rx_in = 0;
		}
		timeout_rx_urt_485 = 0;
}

void RS485_Polling(void)
{
	  switch (rx_state_485)
    {
        case 0:
          if (Uart_rx_in != Uart_rx_out)
          {
              rx_buf_485_temp[Uart_rx_out] = rx_buf_485[Uart_rx_out];
              Uart_rx_out++;
              if (Uart_rx_out >= RX_BUFF_485_SIZE)
              {
                  Uart_rx_out = 0;
              }
              timeout_rx_urt_485 = 0;
              uart_idle_flag = 0;
          }
          else
          {
              if ((timeout_rx_urt_485 > 5) && (uart_idle_flag == 0))
              {
                  uart_idle_flag = 1;
                  rx_state_485 = 1;
              }
          }
          break;
            
				case 1:
					if(Uart_rx_out >= MAX_LENGTH)
					{
            uint16_t index_temp = 0;
            while(Uart_rx_out != 0) {
              
              if(rx_buf_485_temp[index_temp] != 0x46 && rx_buf_485_temp[index_temp] != HEADER_MB_CONFIG_TEMP_RF && rx_buf_485_temp[index_temp] != 0xAA)
              {
                s_modbus_message_rs485* buff = (s_modbus_message_rs485*)&rx_buf_485_temp[index_temp];
                uint16_t crc_cal = CRC16_modbus(&rx_buf_485_temp[index_temp], 6);
                if(crc_cal == ((uint16_t)(buff->crc_16_high << 8) | buff->crc_16_low))
                {
                  if(buff->slave_id == slave_ID)
                  {
                    
                    if(call_back[buff->func_type].f_cb != NULL)
                    {
                      call_back[buff->func_type].f_cb(buff);
                    }
                  }
                  else
                  {
                    if(buff->func_type == FUNC_COMMON)
                    {
                      if(call_back[buff->func_type].f_cb != NULL)
                      {	
                        call_back[buff->func_type].f_cb(buff);
                      }									
                    }
                    else if(buff->func_type == FUNC_MAPPING_RF_ID)
                    {
                      if(call_back[buff->func_type].f_cb != NULL)
                      {	
                        call_back[buff->func_type].f_cb(buff);
                      }									
                    }
                  }
                    Uart_rx_out -= 8;
                    index_temp += 8;
                } else {
                    
                    Uart_rx_out -= 1;
                    index_temp += 1;
                }
              }
              else if((rx_buf_485_temp[index_temp] == 0x46) && (rx_buf_485_temp[index_temp + 1] == 0x57) && (rx_buf_485_temp[index_temp + 2] == 0x44))
              {
                if(Uart_rx_out > 5)
                {
                    uint16_t data_length = rx_buf_485_temp[index_temp + 4];
                    if(rx_buf_485_temp[index_temp + 3] == PORT_FI)
                    {
                      fwd_mode = 1;
                      MID_URT_Transmit(&mURT2, &rx_buf_485_temp[index_temp + 5], data_length, 200);
                    }
                    else if(rx_buf_485_temp[index_temp + 3] ==  PORT_RS485)
                    { 
                      fwd_485_mode = 1;
                      MID_URT_Transmit(&mURT5, &rx_buf_485_temp[index_temp + 5], data_length, 200);
                      Check_Rsp_FWD(&rx_buf_485_temp[index_temp + 5]);
                    }
                    Uart_rx_out -= (data_length + 5);
                    index_temp += (data_length + 5);
                } else {
                  
                  Uart_rx_out = 0;
                }
                
              } else if(rx_buf_485_temp[index_temp] == HEADER_MB_CONFIG_TEMP_RF) {
                  
                  // Cmd config temperature RF :       F0 06 00 01 TempHigh  TempLow  CRCLow CRCHigh
                  // Cmd config delta temperature RF : F0 06 00 02 DeltaHigh DeltaLow CRCLow CRCHigh
                  if(rx_buf_485_temp[index_temp + 1] == CMD_WRITE_MB_CONFIG_TEMP_RF) {
                      
                      uint16_t register_config = (rx_buf_485_temp[index_temp + 2] << 8) | rx_buf_485_temp[index_temp + 3];
                      uint16_t data_config = (rx_buf_485_temp[index_temp + 4] << 8) | rx_buf_485_temp[index_temp + 5];
                      uint16_t crc = (rx_buf_485_temp[index_temp + 6]) | (rx_buf_485_temp[index_temp + 7] << 8);
                      uint16_t crc_cal = CRC16_modbus(&rx_buf_485_temp[index_temp], 6);
                      if(crc == crc_cal) {
                          if(register_config == REG_TEMP_ALARM_RF) {
                              configTempRF(data_config);
                          } else if(register_config == REG_DELTA_TEMP_ALARM_RF) {
                              configDeltaTempRF(data_config);
                          }
                      }
                  }
                  Uart_rx_out -= 8;
                  index_temp += 8;
              } else if(rx_buf_485_temp[index_temp] == 0xAA){
                  uint16_t nLength = rx_buf_485_temp[index_temp + 2] << 8 | rx_buf_485_temp[index_temp + 1];
                  uint16_t nIndexStop = index_temp + nLength + 5;
                  if(nIndexStop < RX_BUFF_485_SIZE) {
                      if( rx_buf_485_temp[nIndexStop] == 0x55) {
                          Uart_rx_out -= (nLength + 6);
                          index_temp += (nLength + 6);
                      } else{
                          Uart_rx_out -= 1;
                          index_temp += 1;
                      }
                  } else {
                      Uart_rx_out -= 1;
                      index_temp += 1;
                  }
              } else {
                
                  Uart_rx_out -= 1;
                  index_temp += 1;
              }
            }
					}
					rx_state_485 = 2;
					break;
          
          
//          case 1:
//					if(Uart_rx_out >= MAX_LENGTH)
//					{
//						if(rx_buf_485_temp[0] != 0x46 && rx_buf_485_temp[0] != HEADER_MB_CONFIG_TEMP_RF)
//						{
////              sendDataURT4(rx_buf_485_temp, Uart_rx_out, 50);
//							s_modbus_message_rs485* buff = (s_modbus_message_rs485*)rx_buf_485_temp;
//							uint16_t crc_cal = CRC16_modbus(rx_buf_485_temp,6);
//							if(crc_cal == ((uint16_t)(buff->crc_16_high << 8) | buff->crc_16_low))
//							{
//								if(buff->slave_id == slave_ID)
//								{
//									if(call_back[buff->func_type].f_cb != NULL)
//									{
//										call_back[buff->func_type].f_cb(buff);
//									}
//								}
//								else
//								{
//									if(buff->func_type == FUNC_COMMON)
//									{
//										if(call_back[buff->func_type].f_cb != NULL)
//										{	
//											call_back[buff->func_type].f_cb(buff);
//										}									
//									}
//									else if(buff->func_type == FUNC_MAPPING_RF_ID)
//									{
//										if(call_back[buff->func_type].f_cb != NULL)
//										{	
//											call_back[buff->func_type].f_cb(buff);
//										}									
//									}
//								}
//							}
//						}
//						else if((rx_buf_485_temp[0] == 0x46) && (rx_buf_485_temp[1] == 0x57) && (rx_buf_485_temp[2] == 0x44))
//						{
//							if(Uart_rx_out > 5)
//							{
//								uint16_t data_length = rx_buf_485_temp[4];
//								if(data_length == ( Uart_rx_out - 5))
//								{
//									if(rx_buf_485_temp[3] == PORT_FI)
//									{
//										fwd_mode = 1;
//										MID_URT_Transmit(&mURT2, &rx_buf_485_temp[5], data_length, 200);
//									}
//									else if(rx_buf_485_temp[3] ==  PORT_RS485)
//									{ 
//										fwd_485_mode = 1;
////										RS485_FWD_DIR_PIN = 1;
////										MID_Delay(1);
//										MID_URT_Transmit(&mURT5, &rx_buf_485_temp[5], data_length, 200);
////										RS485_FWD_DIR_PIN = 0;
//									}
//								}
//							}
//						} else if(rx_buf_485_temp[0] == HEADER_MB_CONFIG_TEMP_RF) {
//                
//                // Cmd config temperature RF :       F0 06 00 01 TempHigh  TempLow  CRCLow CRCHigh
//                // Cmd config delta temperature RF : F0 06 00 02 DeltaHigh DeltaLow CRCLow CRCHigh
//                if(rx_buf_485_temp[1] == CMD_WRITE_MB_CONFIG_TEMP_RF) {
//                    
//                    uint16_t register_config = (rx_buf_485_temp[2] << 8) | rx_buf_485_temp[3];
//                    uint16_t data_config = (rx_buf_485_temp[4] << 8) | rx_buf_485_temp[5];
//                    uint16_t crc = (rx_buf_485_temp[6]) | (rx_buf_485_temp[7] << 8);
//                    uint16_t crc_cal = CRC16_modbus(rx_buf_485_temp, 6);
//                    if(crc == crc_cal) {
//                        if(register_config == REG_TEMP_ALARM_RF) {
//                            configTempRF(data_config);
//                        } else if(register_config == REG_DELTA_TEMP_ALARM_RF) {
//                            configDeltaTempRF(data_config);
//                        }
//                    }
//                }
//            }
//					}
//					rx_state_485 = 2;
//					break;
          
				case 2: {
					timeout_rx_urt_485 = 0;
				  Uart_rx_out = 0;
				  Uart_rx_in = 0;
				  rx_state_485 = 0;
        }
					break;
				default:
					break;
		}
}
/******************************** USER CODE *****************************************/


