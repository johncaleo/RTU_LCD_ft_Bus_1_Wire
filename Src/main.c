#include "main.h"
#include "MG32x02z_ChipInit.h"
#include "MG32x02z_COMMON_MID.h"
#include "gpio.h"
#include "urt.h"
#include "iwdt.h"
#include "tim.h"
#include "flash.h"
#include "control_urt.h"
#include "control_uart_rs485.h"
#include "modbus_rtu.h"
#include "control_uart_rf.h"
#include "control_uart_fi.h"
#include "control_uart_fw.h"
#include "lcd_serial.h"
#include "timer_process.h"
#include "button.h"
#include "control_bus.h"

#define TIME_RESET_WDT_HW               1600 // ms

static void Init_WDT_Hardware(void * pData);
static void Reset_WDT_Hardware(void * pData);

static uint32_t time_tick_100ms = 0;
static uint32_t time_blink_led_tick_ms = 0;
uint16_t rf_timeout = 0;
uint16_t blink_led_time = 1000;

/*********************************** MAIN VER 4.0 BUS 1 Wire***********************************/

int main()
{  
	  ChipInit();
		MID_Init();
		MX_GPIO_Init();
    Init_WDT_Hardware(NULL);
		MX_URT0_Init();
	  MX_URT1_Init();
	  MX_URT4_Init();
	  MX_URT2_Init();
    MX_URT6_Init();   // Init URT forward URT1 -> URT6 (RS485)
    MX_URT7_Init();
    MX_TIM01_Init();
		MX_TIM16_Init();
	  modbus_rtu_init();
	  MX_FLASH_Init();
		FLASH_read_slave_ID();
	  MX_URT5_Init(save_data_config[BAUDRATE_FWD_INDEX] *100);
  	__enable_irq();
	  MID_Delay(100);
	  MX_IWDT_Init();
	  RF_data_init();
    initParameterToken(NULL);   // Init flash store data LCD
    initTempAlarmRF();
    updateCounterTimeOutTSU01(); // Update Counter TimeOut from flash
    updateMaxSlaveRequest();
		initLCD(NULL);              // Init ST7920 LCD driver, init led backlight LCD
    initButtonDriver(NULL);     // Init button
    initControlBus();
    while(1)
    { 
				if((MID_GetTick() - time_tick_100ms) > 300) // 300ms
				{
						time_tick_100ms = MID_GetTick();
						request_slave_data(); // request data from slave
						convert_data_from_mini_ihub();
				}
				if((MID_GetTick() - time_blink_led_tick_ms) > blink_led_time) // blink led
				{
						time_blink_led_tick_ms = MID_GetTick();
						LED_STT2_PIN = ! LED_STT2_PIN;
				}
        ProcessControlBus();
				Process_Timer_Events(); // process check event callback
				check_all_conection();
				RF_device_timeout();
				FI_device_timeout();
				FW_device_timeout();			 
				RS485_Polling();
				RF_Polling();
				FI_Polling();
				FW_Polling();
				IWDT_reload_counter();
    }
}

static void Init_WDT_Hardware(void * pData) {
    
    (void)pData;
    initOutputGPIO(WDT_HARDWARE_STRUCT, WDT_HARDWARE_PIN);
    Reset_WDT_Hardware(NULL); // Reset WDT Hardware
}

static void Reset_WDT_Hardware(void * pData) {
  
    (void)pData;
    WDT_HARDWARE_PIN = 1;
    uint8_t countNop = 100;
    while(countNop) {
        countNop--;
        __nop();
    }
    WDT_HARDWARE_PIN = 0;
    start_timer(TIME_RESET_WDT_HW, Reset_WDT_Hardware, NULL);
}
