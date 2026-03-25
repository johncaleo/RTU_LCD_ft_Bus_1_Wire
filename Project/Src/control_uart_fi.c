#include "control_uart_fi.h"
#if(__MT856_FI_H != 10102022)
#error Sai file mt856_com485.h
#endif

#include "main.h"
#include "urt.h"
#include "gpio.h"
#include "flash.h"
#include "modbus_rtu.h"

static uint16_t Uart_rx_in = 0,Uart_rx_out =0,uart_idle_flag = 1;
static uint8_t rx_buf_rf[RX_BUFF_FI_SIZE];
static uint8_t rx_buf_rf_temp[RX_BUFF_FI_SIZE];
uint8_t rx_state_fi = 0;
uint8_t  timeout_rx_urt_fi = 0;
extern uint8_t fwd_mode;
uint8_t fwd_mode_timeout = 0;
s_rf_data timeout_fi[MAX_FI_SENSOR];

void FI_Rx_URT(uint8_t rx_byte)
{
		rx_buf_rf[Uart_rx_in] = rx_byte;
		if(++Uart_rx_in >= RX_BUFF_FI_SIZE)
		{
			Uart_rx_in = 0;
		}
		timeout_rx_urt_fi = 0;
}

void FI_device_timeout(void)
{
	  static uint32_t time_tick_1000ms;
		if((MID_GetTick() - time_tick_1000ms) > 1000) // 1000ms
		{
				 time_tick_1000ms = MID_GetTick();
			   uint16_t address = 0;
			   for(uint16_t i = 0 ; i < MAX_FI_SENSOR; i++)
			   {
						if(++timeout_fi[i].time_out >= save_data_config[TIMEOUT_FI_INDEX])
						{
							timeout_fi[i].time_out = 0;
							address = (i+MAX_RF_SENSOR)*DATA_RF_FORMAT;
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
				 if(fwd_mode) // timeout 20s
				 {
					 if(++fwd_mode_timeout >= 20)
					 {
						 fwd_mode_timeout = 0;
						 fwd_mode = 0;					 
					 }				 
				 }
				 else
				 {
						fwd_mode_timeout = 0;
				 }
		}
}

void FI_Polling(void)
{
	  switch (rx_state_fi)
    {
        case 0:
            if (Uart_rx_in != Uart_rx_out)
            {
                rx_buf_rf_temp[Uart_rx_out] = rx_buf_rf[Uart_rx_out];
                Uart_rx_out++;
                if (Uart_rx_out >= RX_BUFF_FI_SIZE)
                {
                    Uart_rx_out = 0;
                }
                timeout_rx_urt_fi = 0;
								uart_idle_flag = 0;
            }
            else
            {
                if ((timeout_rx_urt_fi > 15) && (uart_idle_flag == 0))
                {
                    uart_idle_flag = 1;
                    rx_state_fi = 1;
                }
            }
            break;
				case 1:
					//LED_STT2_PIN = !LED_STT2_PIN;
				  if(fwd_mode == 0)
					{
						if(Uart_rx_out ==rx_buf_rf_temp[2])
						{
							s_modbus_message_fi* mess = (s_modbus_message_fi*)rx_buf_rf_temp;
							uint16_t crc_cal = CRC_FI(&rx_buf_rf_temp[2],Uart_rx_out-5);
							uint32_t fi_id = ((uint32_t)(mess->fi_id[3]) << 24) | ((uint32_t)(mess->fi_id[2]) << 16) | \
										 ((uint32_t)(mess->fi_id[1]) << 8) | ((uint32_t)(mess->fi_id[0]));
							if(crc_cal == ((uint16_t)(mess->crc_16_high << 8) | mess->crc_16_low))
							{
								if((mess->start_high == START_BYTE_HIGH) && (mess->start_low == START_BYTE_LOW))
								{
									int8_t id = index_of_rf_ID(fi_id);
									uint16_t address = 0;
									uint16_t data_E = 0;
									if(id >= MAX_RF_SENSOR)
									{	
										/*FORMAT RF DATA - 8 address
											- Du lieu A
											- Du lieu B 
											- Du lieu C
											- Du lieu D
											- Du lieu E
											- available
											- 16byte ID high
											- 16byte ID low
										*/
										address = id*DATA_RF_FORMAT;
										rf_buff_data[address++] = ((uint16_t)(mess->data_A_high)  << 8) | (uint16_t)(mess->data_A_low);	
										rf_buff_data[address++] = ((uint16_t)(mess->data_B_high)  << 8) | (uint16_t)(mess->data_B_low);									
										rf_buff_data[address++] = ((uint16_t)(mess->data_C_high)  << 8) | (uint16_t)(mess->data_C_low);
										rf_buff_data[address++] = ((uint16_t)(mess->data_D_high)  << 8) | (uint16_t)(mess->data_D_low);
										data_E = ((uint16_t)(mess->data_E_high)  << 8) | (uint16_t)(mess->data_E_low);
										if(data_E == 0x120)
										{
											rf_buff_data[address++] = 1;
										}
										else if(data_E == 0xA0)
										{
											rf_buff_data[address++] = 2;
										}
										else
										{
											rf_buff_data[address++] = 0;
										}										
										rf_buff_data[address++] = 0x01; // conection
										rf_buff_data[address++] = (fi_id >> 16) & 0xFFFF;
										rf_buff_data[address++] = (fi_id & 0xFFFF); 
										timeout_fi[id - MAX_RF_SENSOR].time_out = 0;
									}
								}
							}
						}
					}
					else
					{
						//fwd_mode = 0;
						fwd_data(rx_buf_rf_temp,Uart_rx_out,0x01);
					}
					rx_state_fi = 2;
					break;
				case 2:
					timeout_rx_urt_fi = 0;
				  Uart_rx_out = 0;
				  Uart_rx_in = 0;
				  rx_state_fi = 0;
					break;
				default:
					break;
			}
}

uint16_t CRC_FI(uint8_t *data, uint16_t len)
{
		uint8_t num1 = 0;
		uint8_t num2 = 0;
		for (uint16_t i = 0; i < len; ++i) 
	  {
				num1 += data [i];
				num2 ^= data [i];
		}
		return (uint16_t)((num1 << 8) | num2);
}

/******************************** USER CODE *****************************************/


