#include "control_uart_fw.h"
#if(__MT856_FW_H != 11102022)
#error Sai file control_uart_fw.h
#endif

#include "main.h"
#include "urt.h"
#include "gpio.h"
#include "flash.h"
#include "modbus_rtu.h"
#include "timer_process.h"

static uint16_t Uart_rx_in = 0,Uart_rx_out =0,uart_idle_flag = 1;
static uint8_t rx_buf_rf[RX_BUFF_FW_SIZE];
static uint8_t rx_buf_rf_temp[RX_BUFF_FW_SIZE];
uint8_t rx_state_fw = 0;
uint8_t  timeout_rx_urt_fw = 0;
uint8_t fwd_485_mode_timeout = 0;

//NhatTV add flag retry read holding register
static uint8_t flag_retry_read_reg_holding = 0; // 0 = not retry, 1 = retry
static uint8_t count_flag_read_reg_holding = 0;
static uint8_t msg_read_reg_holding[8] = { 0 };
extern uint8_t fwd_485_mode;

static void Process_Retry_FWD(void * pData);
 
void FW_Rx_URT(uint8_t rx_byte)
{
		rx_buf_rf[Uart_rx_in] = rx_byte;
		if(++Uart_rx_in >= RX_BUFF_FW_SIZE)
		{
			Uart_rx_in = 0;
		}
		timeout_rx_urt_fw = 0;
}

void FW_device_timeout(void)
{
	  static uint32_t time_tick_1000ms;
		if((MID_GetTick() - time_tick_1000ms) > 1000) // 1000ms
		{
				 time_tick_1000ms = MID_GetTick();
				 if(fwd_485_mode)
				 {
					 if(++fwd_485_mode_timeout >= save_data_config[TIMEOUT_FWD_INDEX])
					 {
						 fwd_485_mode_timeout = 0;
						 fwd_485_mode = 0;					 
					 }				 
				 }
				 else
				 {
						fwd_485_mode_timeout = 0;
				 }
		}
}

void FW_Polling(void)
{
	  switch (rx_state_fw)
    {
        case 0:
            if (Uart_rx_in != Uart_rx_out)
            {
                rx_buf_rf_temp[Uart_rx_out] = rx_buf_rf[Uart_rx_out];
                Uart_rx_out++;
                if (Uart_rx_out >= RX_BUFF_FW_SIZE)
                {
                    Uart_rx_out = 0;
                }
                timeout_rx_urt_fw = 0;
								uart_idle_flag = 0;
            }
            else
            {
                if ((timeout_rx_urt_fw > 5) && (uart_idle_flag == 0))
                {
                    uart_idle_flag = 1;
                    rx_state_fw = 1;
                }
            }
            break;
				case 1:
				  if(fwd_485_mode == 0)
					{
					}
					else
					{   
              cancel_timer(Process_Retry_FWD);
              flag_retry_read_reg_holding = 0;
              fwd_data(rx_buf_rf_temp,Uart_rx_out,0x02);
					}
					rx_state_fw = 2;
					break;
				case 2:
					timeout_rx_urt_fw = 0;
				  Uart_rx_out = 0;
				  Uart_rx_in = 0;
				  rx_state_fw = 0;
					break;
				default:
					break;
			}
}

static void Process_Retry_FWD(void * pData) {
  
    if(flag_retry_read_reg_holding == 1 && count_flag_read_reg_holding > 0) {
        fwd_485_mode = 1;
        MID_URT_Transmit(&mURT5, msg_read_reg_holding, 8, 200);
        count_flag_read_reg_holding--;
        if(count_flag_read_reg_holding > 0) {
            start_timer(1000, Process_Retry_FWD, NULL);
        }
    }
}

void Check_Rsp_FWD(uint8_t * pData) {
    
    cancel_timer(Process_Retry_FWD);
    memcpy(msg_read_reg_holding, pData, 8);
    count_flag_read_reg_holding = 6;
    flag_retry_read_reg_holding = 1;
    start_timer(1100, Process_Retry_FWD, NULL);
}

/******************************** USER CODE *****************************************/


