/*
 * lcd_display.c
 *
 *  Created on: 26 thg 11, 2024
 *      Author: NhatTV
 */
 
#include <string.h>

#include "MG32x02z_Common_MID.h"
#include "MG32x02z_GPIO_DRV.h"
#include "MG32x02z_TM_MID.h"
#include "MG32x02z.h"
#include "timer_process.h"
#include "lcd_gpio.h"
#include "gpio.h"
#include "tim.h"

#define TIME_LOOP_DIMMING         30  // ms
#define MAX_PERCENT_BL            100 // %
#define MIN_PERCENT_BL            0   // %
#define STEP_PERCENT_BL           2   // %

#define RST_PIN                   6		// Reset chip
#define RS_PIN                    0		// Select chip
#define SCLK_PIN                  2   // SCLK chip
#define DB0_PIN                   4
#define DB7_PIN                   11
#define	BACKLIGHT_PIN             5   // Pin led backlight

#define SPI_GPIO_STRUCT(_index)   PINA(_index)
#define SPI_BASE                  GPIOA
#define DB_GPIO_STRUCT(_index)    PIND(_index)
#define DB_BASE                   GPIOD
#define BACKLIGHT_STRUCT          PINA(BACKLIGHT_PIN)
#define BACKLIGHT_BASE            GPIOA

#define LCD_RST_1                 GPIOA->OUT.W |= 1 << RST_PIN
#define LCD_RST_0                 GPIOA->OUT.W &= ~(1 << RST_PIN)
#define LCD_DBx_1(_pin)           GPIOD->OUT.W |= 1 << _pin
#define LCD_DBx_0(_pin)           GPIOD->OUT.W &= ~(1 << _pin)
#define LCD_RS_1                  GPIOA->OUT.W |= 1 << RS_PIN
#define LCD_RS_0                  GPIOA->OUT.W &= ~(1 << RS_PIN)
#define LCD_SCLK_1                GPIOA->OUT.W |= 1 << SCLK_PIN
#define LCD_SCLK_0                GPIOA->OUT.W &= ~(1 << SCLK_PIN)
#define BACKLIGHT_1               GPIOA->OUT.W |= 1 << BACKLIGHT_PIN
#define BACKLIGHT_0               GPIOA->OUT.W &= ~(1 << BACKLIGHT_PIN)

static uint8_t stateBacklight;
static uint8_t percentBacklight;

static void dimBacklightProcess(void * pData);

/************************************** LCD GPIO Control ********************************/

/**
* @ Init led backlight
**/
void initLedBacklight(void * pData) {
    
    (void)pData;
    initOutputGPIO(BACKLIGHT_STRUCT, BACKLIGHT_PIN);
//    initPinAFS(BACKLIGHT_STRUCT, BACKLIGHT_PIN, 10);
//    initPWMTM20();
    BACKLIGHT_0;
    stateBacklight = OFF_BACKLIGHT;
    percentBacklight = MIN_PERCENT_BL;
}

/**
* @ Control on backlight LCD
**/
void onBacklight(void * pData) {
    
    (void)pData;
    if(stateBacklight == OFF_BACKLIGHT) {
        
        stateBacklight = ON_BACKLIGHT;
        BACKLIGHT_1;
        return;
        startPWMTM20(NULL);
        dimBacklightProcess(NULL);
    }
}

/**
* @ Control off backlight LCD
**/
void offBacklight(void * pData) {
  
    (void)pData;
    if(stateBacklight == ON_BACKLIGHT /*&& percentBacklight >= MAX_PERCENT_BL*/) {

        stateBacklight = OFF_BACKLIGHT;
        BACKLIGHT_0;
        return;
        startPWMTM20(NULL);
        dimBacklightProcess(NULL);
    }
}

/**
* @
**/
static void dimBacklightProcess(void * pData) {
    
    (void)pData;
    if(((stateBacklight == ON_BACKLIGHT) && (percentBacklight < MAX_PERCENT_BL)) || \
            ((stateBacklight == OFF_BACKLIGHT) && (percentBacklight > MIN_PERCENT_BL))) {
        
        if(stateBacklight == ON_BACKLIGHT) {
            percentBacklight += STEP_PERCENT_BL;
        } else {
            if(percentBacklight >= STEP_PERCENT_BL)
                percentBacklight -= STEP_PERCENT_BL;
            else percentBacklight = MIN_PERCENT_BL;
        }
        if(percentBacklight >= MAX_PERCENT_BL) {
            percentBacklight = MAX_PERCENT_BL;
            stopPWMTM20(NULL);
        } else if(percentBacklight == MIN_PERCENT_BL) {
            stopPWMTM20(NULL);
        } else {
            updatePWMTM20(percentBacklight);
            start_timer(TIME_LOOP_DIMMING, dimBacklightProcess, NULL);
        }
    }
}

/**
* @ Reset ST7920 LCD Driver
**/
void resetLCD(void) {
		
	  LCD_RST_0;
		delay_ms(100);
		LCD_RST_1;
		delay_ms(500);	
}

/**
* @ GPIO hardware SPI callback
*/
uint8_t u8g2_gpio_and_delay_gd32(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr) {
		
		if(msg >= U8X8_MSG_GPIO_D0 && msg <= U8X8_MSG_GPIO_D7) {
				uint8_t pinDB = msg - U8X8_MSG_GPIO_D0 + DB0_PIN;
				if (arg_int) LCD_DBx_1(pinDB);
				else LCD_DBx_0(pinDB);
			
		} else {
			
				switch(msg){
					
					case U8X8_MSG_DELAY_NANO :  {
							uint8_t count_nop = 10;
							while(count_nop) {
									__nop();
									count_nop--;
							}
					}
					break;
					
					case U8X8_MSG_GPIO_AND_DELAY_INIT: {
							initOutputGPIO(SPI_GPIO_STRUCT(RST_PIN), RST_PIN);
							initOutputGPIO(SPI_GPIO_STRUCT(RS_PIN), RS_PIN);
							initOutputGPIO(SPI_GPIO_STRUCT(SCLK_PIN), SCLK_PIN);
							for(uint8_t i = DB0_PIN; i <= DB7_PIN; i++) {
									
									initOutputGPIO(DB_GPIO_STRUCT(i), i);
							}
					}
							break;
					
					case U8X8_MSG_DELAY_MILLI:
							delay_ms(arg_int);
					break;
					
					case U8X8_MSG_DELAY_10MICRO:
							__nop();
					break;
					
					case U8X8_MSG_DELAY_100NANO:
							__nop();
					break;
					
					case U8X8_MSG_GPIO_CS1:
							if (arg_int) LCD_RS_1	;
							else LCD_RS_0;
					break;
					
					case U8X8_MSG_GPIO_CS:
							if (arg_int) LCD_RS_1	;
							else LCD_RS_0;
					break;
					
					case U8X8_MSG_GPIO_DC:
							if (arg_int) LCD_RS_1	;
							else LCD_RS_0;
					break;
					
					case U8X8_MSG_GPIO_RESET:
							if (arg_int) LCD_RST_1;
							else LCD_RST_0;
					break;
					
					case U8X8_MSG_GPIO_E:
							if (arg_int) LCD_SCLK_1;
							else LCD_SCLK_0;
					break;
					
					default:
							return 0;
				}
		}
		return 1;
}
