/*
 * lcd_display.c
 *
 *  Created on: 26 thg 11, 2024
 *      Author: NhatTV
 */
 
#include <string.h>
#include "timer_process.h"
#include "lcd_display.h"
#include "lcd_serial.h"
#include "lcd_gpio.h"
#include "gpio.h"
#include "urt.h"
#include "flash.h"
#include "control_uart_rf.h"

#define MODE_0                    0
#define MODE_1										1
#define STR_WHITE_COLOR						0
#define STR_BLACK_COLOR						1
#define STR_TOGGLE_COLOR					2

#define MAX_COORDINATE_X					127
#define MAX_COORDINATE_Y					63
#define WIDTH_DISPLAY							128
#define HEIGHT_DISPLAY						64
#define BUF_DRAW_LEN							50
#define BUF_DRAW_SHORT_LEN				10
#define ALIGN_OFFSET							4
 
#define FONT_UNICODE							u8g2_font_6x12_tf
#define FONT_SIZE									7
#define HEIGHT_LINE								16
#define MAX_LINE									4
#define FONT_MODE									1
#define STR_COLOR									1

#define NUM_OPTION_ONE_SCENE			3
#define NUM_CB_SETTING_SCENE			6
#define NUM_OBJECT_CHANGE					6
#define OFFSET_HEX_TO_STR					0x30

static const char * strMenuOptions[] = {
		"Channel 1",
		"Channel 2",
		"Channel 3",
		"Channel 4",
		"Channel 5",
		"Channel 6",
		"Channel 7",
		"Channel 8",
		"Channel 9",	
		"Sensor",
		"MBA",
		"MCCB",
		"Setup device",
};

static const char * strTypeChannel[] = {
		
		"VOL-COS",
		"CURRENT",
		"ENERGY"
};

static const char * strOptionSetScene[] = {
		"1.SET ID DEVICE",
		"2.SET TI PROPERTIES",
		"3.SET NETWORK",
		"4.SET COMM",
    "5.SET ALARM TEMP",
		"6.SET PASSWORD",
		"7.CLEAR DATABASE",
		"8.REBOOT DEVICE",
		"9.FACTORY RESET"
};

static const char * strObjectChange[NUM_OBJECT_CHANGE] = {
		"ID DEVICE",
		"TI PROPERTIES",
		"NETWORK DEVICE",
		"COMM DEVICE",
    "ALARM TEMP",
		"PASSWORD DEVICE",
};

static void initLCDDriver(void * pData);
static void lcdSetUpBegin(const uint8_t  *font, uint8_t nMode, uint8_t nColor);
static void drawMenuOptionsScene(void);
static void drawChannelScene(void);
static void loopDIStateScene(void * pData);
static void drawSensorScene(uint8_t nIndex);
void changeTypeChannel(evt_button_t nEventButton);
static uint8_t getChannelSensor(evt_button_t nEventButton);
	
static void drawSelectSettingScene(scene_index_t nIndexScene);
static void drawIdDeviceSet(evt_button_t nEventButton);
static void drawNetworkSet(evt_button_t nEventButton);
static void drawCommSet(evt_button_t nEventButton);
static void drawPasswordSet(evt_button_t nEventButton);
static void drawAlarmTempSet(evt_button_t nEventButton);

static uint8_t getHeightLine(line_index_t nIndexLine);
static uint8_t getValueButton(uint8_t nValue, evt_button_t nEventButton);
static float uint32ToFloat(uint32_t nData);

static u8g2_t u8g2Handle; 
scene_index_t sceneIndex;
scene_index_t sceneConfirm;
static uint8_t indexSelection = CHANNEL_1_INDEX;
static type_data_channel_t typeChannel;
static uint8_t indexSensorScene;  // index Temperature Scene
static uint8_t indexRFSensor = 0;
static uint8_t toggleBuffer;
static uint8_t ptrIndex;  // index Pointer LCD change scene
const callback_t funcChangeScene[NUM_CB_SETTING_SCENE] = {
		drawIdDeviceSet, NULL, drawNetworkSet, drawCommSet, drawAlarmTempSet, drawPasswordSet
};

static uint8_t passwordCompare[NUM_PASSWORD] = {0, 0, 0, 0};

/********************************** LCD services *********************************/
 /**
* @ Init LCD driver, init parameter, init Touch, init Led Backlight
**/
void initLCD(void * pData) {
		
		(void)pData;
    initLedBacklight(NULL);  // Init led backlight LCD & PWM TM20 Channel 1
    onBacklight(NULL);       // On backlight
    start_timer(TIME_OFF_BAKCLIGHT, offBacklight, NULL);    // Off backlight after TIME_OFF_BAKCLIGHT milliseconds
  
		initLCDDriver(NULL);  // Setup LCD driver
		sceneIndex = START_SCENE;
		drawSceneIndex(NULL);
		start_timer(TIME_START_SCENE, goToMenuOptions, NULL);
		start_timer(TIME_FOR_AUTO_SCENE, loopAutoSwitchScene, NULL);
		resetRegisterLCD();
}

 /**
 * Init SPI/ 8-bit control ST7920 LCD driver
 */
static void initLCDDriver(void * pData) {
		
		(void)pData;
		u8g2_Setup_st7920_p_128x64_2(&u8g2Handle, U8G2_R0, u8x8_byte_8bit_8080mode, u8g2_gpio_and_delay_gd32);    // Init driver ST7920
		u8g2_InitDisplay(&u8g2Handle);
		u8g2_SetPowerSave(&u8g2Handle, 0);
    resetLCD();   // Reset LCD
    lcdSetUpBegin(FONT_UNICODE, FONT_MODE, STR_COLOR);    // Set font, mode, color LCD
}

/**
* @ LCD Setup
**/
static void lcdSetUpBegin(const uint8_t  *font, uint8_t nMode, uint8_t nColor) {
	
		u8g2_SetFont(&u8g2Handle, font);
		u8g2_SetFontMode(&u8g2Handle, nMode);
		u8g2_SetDrawColor(&u8g2Handle, nColor);
}

/**
* @ Switch Start scene -> Menu options
**/
void goToMenuOptions(void * pData) {
	
		sceneIndex = MENU_OPTIONS_SCENE;
		drawSceneIndex(NULL);
}

/************************************************************************************************
************************************** Draw LCD *************************************************
************************************************************************************************/

/**
* @ Draw page index
*/
void drawSceneIndex(void * pData) {
		
		scene_index_t nIndexScene = sceneIndex;
		u8g2_FirstPage(&u8g2Handle);
		do {
                    
				if(ID_DEVICE_SET_SCENE <= nIndexScene && nIndexScene <= RESET_FACTORY_SCENE) {
							
            drawSelectSettingScene(nIndexScene);
        } else {
            switch((uint8_t)nIndexScene) {
              
                case START_SCENE :
                    drawCenterLine(LINE_1_INDEX, "WELCOME");
                    drawCenterLine(LINE_2_INDEX, "IFC Co.Ltd");
                    drawCenterLine(LINE_3_INDEX, "RTU - LCD");
                    drawCenterLine(LINE_4_INDEX, "Version : 1.30.10.25");
                  break;
                
                case MENU_OPTIONS_SCENE :
                    drawMenuOptionsScene();
                break;
                
                case CHANNEL_1_SCENE   : case CHANNEL_2_SCENE : case CHANNEL_3_SCENE :
                case CHANNEL_4_SCENE   : case CHANNEL_5_SCENE : case CHANNEL_6_SCENE :
                case CHANNEL_7_SCENE   : case CHANNEL_8_SCENE : case CHANNEL_9_SCENE :
                case TEMP_SENSOR_SCENE : case MBA_SCENE       : case MCCB_SCENE      :
                  
                    drawChannelScene();
                break;
                
                case LOGIN_SETTING_SCENE :
                    drawCenterLine(LINE_1_INDEX, "SETUP DEVICE");
                    drawRightLine(LINE_2_INDEX, "Enter password:");
                    drawCenterLine(LINE_3_INDEX, " 0 - - - ");
                    ptrIndex = 0;
                    toggleBuffer = 0;
                    passwordCompare[0] = 0;
                    passwordCompare[1] = 0;	
                    passwordCompare[2] = 0;	
                    passwordCompare[3] = 0;	
                    start_timer(TIME_LOOP_LOGIN_SETTING, loopSettingSceneProcess, NULL);
                break;
               
                case PASSWORD_INCORRECT_SCENE :
                    
                    drawCenterLine(LINE_2_INDEX, "PASSWORD INCORRECT");
                    sceneIndex = LOGIN_SETTING_SCENE;
                    start_timer(TIME_CHANGE_SCENE_DFT, drawSceneIndex, NULL);
                    start_timer(TIME_CHANGE_SCENE_DFT + TIME_LOOP_LOGIN_SETTING, loopSettingSceneProcess, NULL);
                break;
                
                case CONFIRM_CONFIG_DATA_SCENE : {
                    if(sceneConfirm == CLEAR_DATABASE_SCENE)
                        drawCenterLine(LINE_1_INDEX, "Confirm clear DB");
                    else if(sceneConfirm == REBOOT_SCENE) {
                        drawCenterLine(LINE_1_INDEX, "Confirm reboot");
                    } else {
                        drawCenterLine(LINE_1_INDEX, "Confirm factory reset");
                    }
                    drawCenterLine(LINE_2_INDEX, "device?");
                    drawRightLine(LINE_4_INDEX, "[NO]");
                    drawLeftLine(LINE_4_INDEX, "[YES]");
                }								
                break;
                
                case CONFIRM_SETTING_SCENE : {
                      
                    uint8_t nIndexObject = (uint8_t)(sceneConfirm - ID_DEVICE_CHANGE_SCENE);
                    drawCenterLine(LINE_1_INDEX, "Confirm changing the");
                    if(nIndexObject < NUM_OBJECT_CHANGE) {
                        drawCenterLine(LINE_2_INDEX, strObjectChange[nIndexObject]);
                    }
                    drawRightLine(LINE_4_INDEX, "[NO]");
                    drawLeftLine(LINE_4_INDEX, "[YES]");
                }
                break;
                
                default :
                  
                break;
            }
        }
		} while (u8g2_NextPage(&u8g2Handle));
}

/* draw center */
void drawCenterLine(line_index_t nIndexLine, const char * pData) {
	
		uint8_t width = (WIDTH_DISPLAY - u8g2_GetUTF8Width(&u8g2Handle, pData))/2;
		uint8_t height = getHeightLine(nIndexLine);
		u8g2_DrawUTF8(&u8g2Handle, width, height, pData);
}

/* draw right line index */
void drawRightLine(line_index_t nIndexLine, const char * pData) {
	
		uint8_t width = ALIGN_OFFSET;
		uint8_t height = getHeightLine(nIndexLine);
		u8g2_DrawUTF8(&u8g2Handle, width, height, pData);
}

/* draw left line index */
void drawLeftLine(line_index_t nIndexLine, const char * pData) {
	
		uint8_t width = WIDTH_DISPLAY - u8g2_GetUTF8Width(&u8g2Handle, pData) - ALIGN_OFFSET;
		uint8_t height = getHeightLine(nIndexLine);
		u8g2_DrawUTF8(&u8g2Handle, width, height, pData);
}

/* draw left line index */
void drawLeftLine_2(line_index_t nIndexLine, const char * pData) {
	
		uint8_t width = WIDTH_DISPLAY/2 + ALIGN_OFFSET;
		uint8_t height = getHeightLine(nIndexLine);
		u8g2_DrawUTF8(&u8g2Handle, width, height, pData);
}

/* draw right center index */
void drawRightCenterLine(line_index_t nIndexLine, const char * pData) {
		
		uint8_t width = WIDTH_DISPLAY/2;
		uint8_t height = getHeightLine(nIndexLine);
		u8g2_DrawUTF8(&u8g2Handle, width, height, pData);
}

void drawValueRightLine(line_index_t nIndexLine, const char * prefix, uint32_t nValue, const char * suffix) {
	
		uint8_t width = ALIGN_OFFSET;
		uint8_t height = getHeightLine(nIndexLine);
		char buffer[BUF_DRAW_LEN];
		float nBuffer = uint32ToFloat(nValue);
		if(nBuffer >= 1000 && (!strcmp(suffix, "°C"))) {
				nBuffer = 999;
		}
		if(nValue != DATA_REG_EMPTY) {
				snprintf(buffer, sizeof(buffer), "%s:%.1f%s", prefix, nBuffer, suffix);
		} else {
				snprintf(buffer, sizeof(buffer), "%s: --", prefix);
		}
		u8g2_DrawUTF8(&u8g2Handle, width, height, buffer);
}

void drawLeftValueLine(line_index_t nIndexLine, const char * prefix, uint32_t nValue, const char * suffix) {
		
		uint8_t width =  WIDTH_DISPLAY/2 + ALIGN_OFFSET;
		uint8_t height = getHeightLine(nIndexLine);
		char buffer[BUF_DRAW_LEN];
		float nBuffer = uint32ToFloat(nValue);
		if(nBuffer >= 1000 && (!strcmp(suffix, "°C"))) {
				nBuffer = 999;
		}
    if (!strcmp(suffix, "%")) {
        nBuffer = nBuffer * 10;
    }
		if(nValue != DATA_REG_EMPTY) {
				if(!strcmp(suffix, "")) { // Cos
						snprintf(buffer, sizeof(buffer), "%s:%.2f", prefix, nBuffer);
				} else {
						snprintf(buffer, sizeof(buffer), "%s:%.1f%s", prefix, nBuffer, suffix);
				}
		} else {
				snprintf(buffer, sizeof(buffer), "%s: --", prefix);
		}
		u8g2_DrawUTF8(&u8g2Handle, width, height, buffer);
}

void drawEnergyRightLine(line_index_t nIndexLine, const char * prefix, uint32_t nValue, const char * suffix) {
	
		uint8_t width = ALIGN_OFFSET;
		uint8_t height = getHeightLine(LINE_1_INDEX) + 11*(nIndexLine + 1) + 2; // fix
		char buffer[BUF_DRAW_LEN];
		if(nValue != DATA_REG_EMPTY) {
				snprintf(buffer, sizeof(buffer), "%s:%.1f%s", prefix, uint32ToFloat(nValue), suffix);
		} else {
				snprintf(buffer, sizeof(buffer), "%s: --", prefix);
		}
		u8g2_DrawUTF8(&u8g2Handle, width, height, buffer);
}

void drawValueLineFree(line_index_t nIndexLine, uint8_t isLeft, const char * prefix, const char * pValue, const char * suffix) {
	
    uint8_t width =  WIDTH_DISPLAY/2 + ALIGN_OFFSET;
    if((bool)isLeft == false) {
        width = ALIGN_OFFSET;
    }
		uint8_t height = getHeightLine(nIndexLine);
		char buffer[BUF_DRAW_LEN];
		snprintf(buffer, sizeof(buffer), "%s:%s%s", prefix, pValue, suffix);
		u8g2_DrawUTF8(&u8g2Handle, width, height, buffer);
}

/******************************** Draw setting scene **********************************/
/**
* @ Select channel scene
**/
static void drawMenuOptionsScene(void) {
	
		drawCenterLine(LINE_1_INDEX, "MENU OPTIONS");
		uint8_t page = indexSelection/NUMBER_CHANNEL_ONE_PAGE;
		uint8_t optionOfPage = indexSelection%NUMBER_CHANNEL_ONE_PAGE;
		for(uint8_t i = 0; i < NUMBER_CHANNEL_ONE_PAGE; i++) {
				
				char buffer[BUF_DRAW_LEN];
				uint8_t numberOption = page*NUMBER_CHANNEL_ONE_PAGE + i;
				if(numberOption < NUMBER_MENU_OPTIONS) {
						if(i == optionOfPage) {
								u8g2_SetFontMode(&u8g2Handle, 1);
								u8g2_SetDrawColor(&u8g2Handle, STR_BLACK_COLOR);
								u8g2_DrawBox(&u8g2Handle, ALIGN_OFFSET/2, getHeightLine(LINE_2_INDEX + optionOfPage) - FONT_SIZE - 1, WIDTH_DISPLAY - ALIGN_OFFSET, FONT_SIZE + 2);
								u8g2_SetDrawColor(&u8g2Handle, STR_WHITE_COLOR);	
								snprintf(buffer, sizeof(buffer), "%d.", indexSelection + 1);
								strcat(buffer, strMenuOptions[indexSelection]);
								drawRightLine(LINE_2_INDEX + i, buffer);
								u8g2_SetDrawColor(&u8g2Handle, STR_BLACK_COLOR);
						} else {
							
								snprintf(buffer, sizeof(buffer), "%d.", page*NUMBER_CHANNEL_ONE_PAGE + i + 1);
								strcat(buffer, strMenuOptions[numberOption]);
								drawRightLine(LINE_2_INDEX + i, buffer);
						}
				}
		}
}

/**
* @ Up/down switch channel
**/
void changeMenuOptions(evt_button_t nEventButton) {
	
		if(nEventButton == UP_BUTTON) {
			
				if(indexSelection == CHANNEL_1_INDEX) {
						indexSelection = SELECTION_SETTING_INDEX;
				} else {
						indexSelection--;
				}
		} else if(nEventButton == DOWN_BUTTON) {
			
				if(indexSelection == SELECTION_SETTING_INDEX) {
						indexSelection = CHANNEL_1_INDEX;
				} else {
						indexSelection++;
				}
		} else if(nEventButton == ENTER_BUTTON) {
				
				if(indexSelection == SELECTION_SETTING_INDEX) {
						
						sceneIndex = LOGIN_SETTING_SCENE;
				} else {
						if(!hasDataSelection(indexSelection)) {
									
								u8g2_FirstPage(&u8g2Handle);
								do {
										
										drawCenterLine(LINE_2_INDEX, strMenuOptions[indexSelection]);
										drawCenterLine(LINE_3_INDEX, "has NO data");
								} while(u8g2_NextPage(&u8g2Handle));
								start_timer(TIME_CHANGE_SCENE_DFT, drawSceneIndex, NULL);
								return;
						}
						sceneIndex = indexSelection + MENU_OPTIONS_SCENE + 1; // select channel or mba/ mccb/ setup device
						if(sceneIndex >= CHANNEL_1_SCENE && sceneIndex <= CHANNEL_9_SCENE) {
								typeChannel = DATA_VOLTAGE;
						} else if(sceneIndex == TEMP_SENSOR_SCENE) {
								indexSensorScene = 0;
                indexRFSensor = 0;
								for(uint8_t i = 0; i < NUMBER_CHANNEL_SENSOR; i++) {
										if(hasDataSensorChannel(i)) {
												indexSensorScene = i;
												break;
										}
								}
						}
				}
		}
		drawSceneIndex(NULL);
}

/**
* @ Draw channel x scene
**/
static void drawChannelScene(void) {
		
		// draw channel 1 - channel 9, draw mba, draw mccb
		u8g2_SetFontMode(&u8g2Handle, 1);
		u8g2_SetDrawColor(&u8g2Handle, STR_BLACK_COLOR);
		char bufferIcon[BUF_DRAW_SHORT_LEN];
		uint8_t indexChannel = sceneIndex - CHANNEL_1_SCENE;
		snprintf(bufferIcon, sizeof(bufferIcon), "%s", strMenuOptions[indexChannel]);
		u8g2_DrawBox(&u8g2Handle, ALIGN_OFFSET/2, getHeightLine(LINE_1_INDEX) - FONT_SIZE - 1, u8g2_GetUTF8Width(&u8g2Handle, bufferIcon) + 5, FONT_SIZE + 2);
		u8g2_SetDrawColor(&u8g2Handle, STR_WHITE_COLOR);
		drawRightLine(LINE_1_INDEX, bufferIcon);
		u8g2_SetDrawColor(&u8g2Handle, STR_BLACK_COLOR);
		
		if(sceneIndex == MBA_SCENE) {
				
				drawLeftLine(LINE_1_INDEX, "TEMPERATURE");
      	drawValueRightLine(LINE_2_INDEX, "Ta", readRegSensor(1, 0), "°C");
				drawValueRightLine(LINE_3_INDEX, "Tb", readRegSensor(1, 1), "°C");
				drawValueRightLine(LINE_4_INDEX, "Tc", readRegSensor(1, 2), "°C");
				drawLeftValueLine(LINE_2_INDEX, "Tn", readRegSensor(1, 3), "°C");
				drawLeftValueLine(LINE_3_INDEX, "T1", readRegSensor(1, 4), "°C");
				drawLeftValueLine(LINE_4_INDEX, "Per", readRegSensor(1, 5), "%");
      
		} else if(sceneIndex == MCCB_SCENE) {
				
				drawLeftLine(LINE_1_INDEX, "TEMPERATURE");
      	drawValueRightLine(LINE_2_INDEX, "Ta", readRegSensor(0, 0), "°C");
				drawValueRightLine(LINE_3_INDEX, "Tb", readRegSensor(0, 1), "°C");
				drawValueRightLine(LINE_4_INDEX, "Tc", readRegSensor(0, 2), "°C");
				drawLeftValueLine(LINE_2_INDEX, "Tn", readRegSensor(0, 3), "°C");
				drawLeftValueLine(LINE_3_INDEX, "T1", readRegSensor(0, 4), "°C");
				drawLeftValueLine(LINE_4_INDEX, "Per", readRegSensor(0, 5), "%");
		} else if(sceneIndex == TEMP_SENSOR_SCENE) {

				drawSensorScene(indexSensorScene);
        start_timer(500, loopDIStateScene, NULL);
		} else {
				drawLeftLine_2(LINE_1_INDEX, strTypeChannel[typeChannel]);
				switch(typeChannel) {
						
						case DATA_VOLTAGE :
								drawValueRightLine(LINE_2_INDEX, "Ua", readRegChannel(indexChannel, 0), "V");
								drawValueRightLine(LINE_3_INDEX, "Ub", readRegChannel(indexChannel, 1), "V");
								drawValueRightLine(LINE_4_INDEX, "Uc", readRegChannel(indexChannel, 2), "V");
								drawLeftValueLine(LINE_2_INDEX, "CosA", readRegChannel(indexChannel, 7), "");
								drawLeftValueLine(LINE_3_INDEX, "CosB", readRegChannel(indexChannel, 8), "");
								drawLeftValueLine(LINE_4_INDEX, "CosC", readRegChannel(indexChannel, 9), "");
						break;
						
						case DATA_CURRENT :
								drawValueRightLine(LINE_2_INDEX, "Ia", readRegChannel(indexChannel, 3), " A");
								drawValueRightLine(LINE_3_INDEX, "Ib", readRegChannel(indexChannel, 4), " A");
								drawValueRightLine(LINE_4_INDEX, "Ic", readRegChannel(indexChannel, 5), " A");
                if(indexChannel == 0) {
                    
//                    drawLeftValueLine(LINE_2_INDEX, "In", readRegChannel(indexChannel, 6), " A");
                    uint32_t nValueReg = readRegChannel(indexChannel, 6);
                    uint8_t width =  WIDTH_DISPLAY/2 + ALIGN_OFFSET;
                    uint8_t height = getHeightLine(LINE_2_INDEX);
                    char buffer[BUF_DRAW_LEN];
                    float nBuffer = uint32ToFloat(nValueReg);
                    if(nValueReg != DATA_REG_EMPTY) {
                        snprintf(buffer, sizeof(buffer), "%s:%.2f%s", "In", nBuffer, " A");
                    } else {
                        snprintf(buffer, sizeof(buffer), "%s: --", "In");
                    }
                    u8g2_DrawUTF8(&u8g2Handle, width, height, buffer);                  
                }           
						break;
						
						case DATA_ENERGY :
								drawEnergyRightLine(LINE_1_INDEX, "P1", readRegChannel(indexChannel, 10), " kWh");
								drawEnergyRightLine(LINE_2_INDEX, "P2", readRegChannel(indexChannel, 11), " kWh");
								drawEnergyRightLine(LINE_3_INDEX, "Q1", readRegChannel(indexChannel, 12), " kWh");
								drawEnergyRightLine(LINE_4_INDEX, "Q2", readRegChannel(indexChannel, 13), " kWh");
						break;
				}
		}
}

static void loopDIStateScene(void * pData) {
    /* Index = 0 - 6 : sensor temperature
       Index = 7 : DI State
       Index = 8 : RF Temperature */
    if (indexSensorScene == 7 /* Index DI State Scene */ ) {
      
        drawSensorScene(indexSensorScene);
        start_timer(500, loopDIStateScene, NULL);
    }
}

/**
* @ Draw Sensor Temperature/ RF Sensor
**/
static void drawSensorScene(uint8_t nIndex) {
	
		if(nIndex < NUMBER_CHANNEL_SENSOR - 1) {
				
        if (nIndex == NUMBER_CHANNEL_SENSOR - 2) {
            
            drawLeftLine(LINE_1_INDEX, "DI STATE");
            drawCenterLine(LINE_2_INDEX, "1  2  3  4  5  6");
            uint8_t nInput = (DATA_IN6_PIN << 5) | (DATA_IN5_PIN << 4) | (DATA_IN4_PIN << 3) | (DATA_IN3_PIN << 2) | (DATA_IN2_PIN << 1) | (DATA_IN1_PIN);
            char pStrDI[7];
            for (int i = 0; i < 6; i++)
                pStrDI[i] = (nInput & (1 << i)) ? 'X' : 'O';
            pStrDI[6] = '\0';

            char pStrDataDI[24];
            snprintf(pStrDataDI, sizeof(pStrDataDI), "%c  %c  %c  %c  %c  %c",
                     pStrDI[0], pStrDI[1], pStrDI[2], pStrDI[3], pStrDI[4], pStrDI[5]);

            drawCenterLine(LINE_3_INDEX, pStrDataDI);
            drawRightLine(LINE_4_INDEX,"X = OFF");
            drawLeftLine(LINE_4_INDEX,"O = ON");
        } else {
            char bufferIcon[BUF_DRAW_SHORT_LEN];
            snprintf(bufferIcon, sizeof(bufferIcon), "Channel %d", nIndex + 1);
            drawLeftLine_2(LINE_1_INDEX, bufferIcon);
            drawValueRightLine(LINE_2_INDEX, "Ta", readRegSensor(nIndex, 0), "°C");
            drawValueRightLine(LINE_3_INDEX, "Tb", readRegSensor(nIndex, 1), "°C");
            drawValueRightLine(LINE_4_INDEX, "Tc", readRegSensor(nIndex, 2), "°C");
            drawLeftValueLine(LINE_2_INDEX, "Tn",  readRegSensor(nIndex, 3),  "°C");
            drawLeftValueLine(LINE_3_INDEX, "T1",  readRegSensor(nIndex, 4),  "°C");
            drawLeftValueLine(LINE_4_INDEX, "Per", readRegSensor(nIndex, 5), "%");
        }
		} else if(nIndex == NUMBER_CHANNEL_SENSOR - 1) {  // RF Sensor temperature
         
        int8_t idx = index_map_rf_ID_from(indexRFSensor);
        if(idx == -1) {
            return;
        }
        char bufferIcon[BUF_DRAW_SHORT_LEN];
				snprintf(bufferIcon, sizeof(bufferIcon), "Id:%d", 0xFFFF & rf_id_mapping[idx]);
				drawLeftLine_2(LINE_1_INDEX, bufferIcon);
        uint16_t address = idx*DATA_RF_FORMAT + 1;
        uint16_t temp = rf_buff_data[address++];
        uint16_t bat = rf_buff_data[address++];
        int8_t rssi = rf_buff_data[address++] & 0xFF;
        rssi = (0x80 - (rssi & 0x7F));
        char str_Buffer[48];
        sprintf(str_Buffer, "%d.%d", temp/10, temp%10);
        drawValueLineFree(LINE_2_INDEX, false, "Temp", str_Buffer, " °C");
        sprintf(str_Buffer, "%d", bat);
				drawValueLineFree(LINE_3_INDEX, false, "Battery", str_Buffer, " mV");
        sprintf(str_Buffer, "-%d", rssi);
				drawValueLineFree(LINE_4_INDEX, false, "RSSI", str_Buffer, "");
        indexRFSensor = idx;
    }
}

/**
* @ Auto switch scene
**/
void loopAutoSwitchScene(void * pData) {
		
		type_data_channel_t typeOld = typeChannel;
		scene_index_t sceneOld = sceneIndex;
		uint8_t selectionBff = indexSelection;
    if(ID_DEVICE_CHANGE_SCENE <= sceneIndex && sceneIndex <= CONFIRM_SETTING_SCENE) {
        
        // Config scene
        start_timer(TIME_LOOP_AUTO_SCENE, loopAutoSwitchScene, NULL);
				return;
    }      
		switch(sceneIndex) {
			
				case CHANNEL_1_SCENE : case CHANNEL_2_SCENE : case CHANNEL_3_SCENE :
				case CHANNEL_4_SCENE : case CHANNEL_5_SCENE : case CHANNEL_6_SCENE :
				case CHANNEL_7_SCENE : case CHANNEL_8_SCENE : case CHANNEL_9_SCENE :
						if(typeChannel == DATA_ENERGY) {
						
								typeChannel = DATA_VOLTAGE;
								sceneIndex++;
						} else {
								typeChannel++;
						}
				break;
				
				case TEMP_SENSOR_SCENE :
						if(indexSensorScene == NUMBER_CHANNEL_SENSOR - 1) {
                if(indexRFSensor < (MAX_MAPPING_SENSOR - 1)) {                    
                    indexRFSensor++;
                } else {                  
                    sceneIndex++;
                    indexSensorScene = 0;
                    indexRFSensor = 0;
                }
						} else {
                indexSensorScene++;
						}
				break;
				
				case MBA_SCENE :
						sceneIndex++;
				break;
        
				default :
						sceneIndex = CHANNEL_1_SCENE;
						typeChannel = DATA_VOLTAGE;
				break;
		}
		
		if(sceneIndex == TEMP_SENSOR_SCENE) {
				if(sceneOld != TEMP_SENSOR_SCENE) {
            
						indexSensorScene = 0;
            indexRFSensor = 0;
        }
        if(indexSensorScene < NUMBER_CHANNEL_SENSOR - 1) {
            for(uint8_t i = indexSensorScene; i < NUMBER_CHANNEL_SENSOR - 1; i++) {
                if(hasDataSensorChannel(i)) {
                    indexSensorScene = i;
                    break;
                }
                if(i == NUMBER_CHANNEL_SENSOR - 2) {
                    indexSensorScene = NUMBER_CHANNEL_SENSOR - 1;
                }
            }
        }
        if(indexSensorScene == NUMBER_CHANNEL_SENSOR - 1) {
            int8_t buf = index_map_rf_ID_from(indexRFSensor);
            if(buf == -1 || buf < indexRFSensor) {
                sceneIndex++;
                indexSensorScene = 0;
                indexRFSensor = 0;
            } else {
                indexRFSensor = buf;
            }
        }
		}
		indexSelection = sceneIndex - CHANNEL_1_SCENE;
		
		if(!hasDataSelection(indexSelection)) { // index scene tiep theo khong co data  => tiep tuc check

				for(uint8_t i = indexSelection + 1; i < SELECTION_SETTING_INDEX; i++) {
						if(hasDataSelection(i)) {
                if(i == TEMP_SENSOR_INDEX) {
                    typeChannel = DATA_ENERGY;
                    sceneIndex = CHANNEL_9_SCENE;
                    start_timer(50, loopAutoSwitchScene, NULL); // => Chuyen sang sensor scene
                    return;
                }
								sceneIndex = CHANNEL_1_SCENE + i;
								indexSelection = i;
								typeChannel = DATA_VOLTAGE;
								drawSceneIndex(NULL);
								start_timer(TIME_LOOP_AUTO_SCENE, loopAutoSwitchScene, NULL);
								return;
						}
				}
				for(uint8_t i = CHANNEL_1_INDEX; i < indexSelection; i++) {
						if(hasDataSelection(i)) {
                if(i == TEMP_SENSOR_INDEX) {
                    typeChannel = DATA_ENERGY;
                    sceneIndex = CHANNEL_9_SCENE;
                    start_timer(50, loopAutoSwitchScene, NULL); // => Chuyen sang sensor scene
                    return;
                }
								sceneIndex = CHANNEL_1_SCENE + i;
								indexSelection = i;
								typeChannel = DATA_VOLTAGE;
								drawSceneIndex(NULL);
								start_timer(TIME_LOOP_AUTO_SCENE, loopAutoSwitchScene, NULL);
								return;
						}
				}
				sceneIndex = sceneOld;
				typeChannel = typeOld;
				indexSelection = selectionBff;
				start_timer(TIME_FOR_AUTO_SCENE, loopAutoSwitchScene, NULL);
				return;
		}
		drawSceneIndex(NULL);
		start_timer(TIME_LOOP_AUTO_SCENE, loopAutoSwitchScene, NULL);
}	

/**
* @ Change type channel
**/
void changeTypeChannel(evt_button_t nEventButton) {
	
		if(nEventButton == UP_BUTTON) {
				
				if(typeChannel == DATA_VOLTAGE) {
						typeChannel = DATA_ENERGY;
				}	else {
						typeChannel--;
				}
		} else if(nEventButton == DOWN_BUTTON) {
			
				if(typeChannel == DATA_ENERGY) {
						typeChannel = DATA_VOLTAGE;
				}	else {
						typeChannel++;
				}				
		}
		drawSceneIndex(NULL);
}

/**
* @
**/
void changeChannelSensor(evt_button_t nEventButton) {
		
		uint8_t channelHasData = getChannelSensor(nEventButton) ;
		if(channelHasData < NUMBER_CHANNEL_SENSOR) {
	
				indexSensorScene = channelHasData;
				drawSceneIndex(NULL);
		}
}

/**
* @ Get channel sensor temperature has data
**/
//static uint8_t getChannelSensor(evt_button_t nEventButton) {
//		
//		uint8_t index = indexSensorScene;
//		if(nEventButton == UP_BUTTON) {
//        if(index == NUMBER_CHANNEL_SENSOR - 1) { // RF sensor
//            int8_t buf = index_map_rf_ID_from_reverse(indexRFSensor - 1);
//            if(buf < indexRFSensor && buf != -1) {
//                indexRFSensor = buf;
//                return index;
//            }
//        }
//				for(uint8_t i = 0; i < NUMBER_CHANNEL_SENSOR; i++) {
//          
//						if(index == 0) {
//								index = NUMBER_CHANNEL_SENSOR - 1;
//						} else {
//								index--;
//						}
//            if(hasDataSensorChannel(index) && index != NUMBER_CHANNEL_SENSOR - 1) {
//								return index;
//						}
//				}
//		} else if(nEventButton == DOWN_BUTTON) {
//        if(index == NUMBER_CHANNEL_SENSOR - 1) { // RF sensor
//            int8_t buf = index_map_rf_ID_from(indexRFSensor + 1);
//            if(buf > indexRFSensor) {
//                indexRFSensor = buf;
//                return index;
//            }
//        }
//				for(uint8_t i = 0; i < NUMBER_CHANNEL_SENSOR; i++) {
//						
//						if(index == NUMBER_CHANNEL_SENSOR - 1) {
//								index = 0;
//						} else {
//								index++;
//						}

//            if(hasDataSensorChannel(index) && index != NUMBER_CHANNEL_SENSOR - 1) {
//								return index;
//						}
//				}
//		}
//		return NUMBER_CHANNEL_SENSOR;
//}
static uint8_t getChannelSensor(evt_button_t nEventButton) {
    uint8_t index = indexSensorScene;

    if (nEventButton == UP_BUTTON || nEventButton == DOWN_BUTTON) {
        bool isUp = (nEventButton == UP_BUTTON);

        if (index == NUMBER_CHANNEL_SENSOR - 1) { // RF sensor
            int8_t buf = isUp 
                ? index_map_rf_ID_from_reverse(indexRFSensor - 1)
                : index_map_rf_ID_from(indexRFSensor + 1);

            if (buf != -1 && ((isUp && buf < indexRFSensor) || (!isUp && buf > indexRFSensor))) {
                indexRFSensor = buf;
                return index;
            }
        }

        for (uint8_t i = 0; i < NUMBER_CHANNEL_SENSOR; i++) {
            index = isUp
                ? (index == 0 ? NUMBER_CHANNEL_SENSOR - 1 : index - 1)
                : (index == NUMBER_CHANNEL_SENSOR - 1 ? 0 : index + 1);

            if (hasDataSensorChannel(index)) {
              
                if (index == NUMBER_CHANNEL_SENSOR - 1) { // RF sensor
                    int8_t buf = isUp 
                        ? index_map_rf_ID_from_reverse(MAX_MAPPING_SENSOR - 1)
                        : index_map_rf_ID_from(0);

                    if (buf != -1) {
                        indexRFSensor = buf;
                        return index;
                    }
                } else {
                  
                    return index;
                }
            }
        }
    }

    return NUMBER_CHANNEL_SENSOR;
}

/**
* @ Login setting process
**/
void loopSettingSceneProcess(void * pData) {
		
		if(sceneIndex == LOGIN_SETTING_SCENE) {
			
				drawLoginScene(RELEASE_BUTTON);
		} else if(sceneIndex >= ID_DEVICE_CHANGE_SCENE && sceneIndex <= PASSWORD_CHANGE_SCENE) {
			
				drawChangeScene(RELEASE_BUTTON);
		}
		start_timer(TIME_LOOP_LOGIN_SETTING, loopSettingSceneProcess, NULL);
}

/**
* @ Draw change Scene with event button : EXIT_BUTTON, ENTER_BUTTON, UP_BUTTON, DOWN_BUTTON
**/
void drawChangeScene(evt_button_t nEventButton) {
		
		uint8_t indexFunc = sceneIndex - ID_DEVICE_CHANGE_SCENE;
		if(indexFunc < NUM_CB_SETTING_SCENE) {
				if(funcChangeScene[indexFunc] != NULL)
						funcChangeScene[indexFunc](nEventButton); // change device Scene
				else {
						cancel_timer(loopSettingSceneProcess);
						sceneIndex -= (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE + 1);
						drawSceneIndex(NULL);
				}
		}
}

/**
* @ Login setting handle
*/
void drawLoginScene(evt_button_t nEventButton) {
	
		if(nEventButton == ENTER_BUTTON) {
				if(ptrIndex == (NUM_PASSWORD - 1)) {
						sceneIndex = ID_DEVICE_SET_SCENE;
						for(uint8_t i = 0; i < NUM_PASSWORD; i++) {
							
								if(passwordCompare[i] != parameterToken[TOKEN_PASSWORD][i]) {
										sceneIndex = PASSWORD_INCORRECT_SCENE;
								}
						}
						cancel_timer(loopSettingSceneProcess);
						drawSceneIndex(NULL);
						return;
				} else {
						ptrIndex++;
				}
		} else if(nEventButton == UP_BUTTON || nEventButton == DOWN_BUTTON) {
			
				cancel_timer(loopSettingSceneProcess);
				start_timer(TIME_LOOP_LOGIN_SETTING, loopSettingSceneProcess, NULL);
				passwordCompare[ptrIndex] = getValueButton(passwordCompare[ptrIndex], nEventButton);
		}
		char bufferStr[NUM_PASSWORD];
		
		for(uint8_t i = 0; i < NUM_PASSWORD; i++) {
				if(i < ptrIndex) {
						bufferStr[i] = '*';
				} else if(i == ptrIndex) {
						bufferStr[i] = passwordCompare[i] + OFFSET_HEX_TO_STR; 
				} else {
						bufferStr[i] = '-';
				}
		}
		
		if(nEventButton == RELEASE_BUTTON) {
				toggleBuffer = ~toggleBuffer;
				if(!toggleBuffer) {
						bufferStr[ptrIndex] = ' ';
				}
		}
		
		u8g2_FirstPage(&u8g2Handle);
		do {
				char buffer[BUF_DRAW_LEN];
				drawCenterLine(LINE_1_INDEX, "SETUP DEVICE");
				drawRightLine(LINE_2_INDEX, "Enter password:");
				snprintf(buffer, sizeof(buffer), " %c %c %c %c ", bufferStr[0], bufferStr[1], bufferStr[2], bufferStr[3]);
				drawCenterLine(LINE_3_INDEX, buffer);
		} while(u8g2_NextPage(&u8g2Handle));
}

/**
* @ Draw Select Setting Scene
**/
static void drawSelectSettingScene(scene_index_t nIndexScene) {
	
		drawCenterLine(LINE_1_INDEX, "SETUP DEVICE");
		uint8_t offsetOption = (nIndexScene - ID_DEVICE_SET_SCENE);
		uint8_t page = offsetOption/NUM_OPTION_ONE_SCENE;
		uint8_t index = offsetOption%NUM_OPTION_ONE_SCENE;
		for(uint8_t i = 0; i < NUM_OPTION_ONE_SCENE; i++) {
				
				if((page * NUM_OPTION_ONE_SCENE + i) > (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE)) return;
				if(i == index) {
						u8g2_SetFontMode(&u8g2Handle, 1);
						u8g2_SetDrawColor(&u8g2Handle, STR_BLACK_COLOR);
						u8g2_DrawBox(&u8g2Handle, ALIGN_OFFSET/2, getHeightLine(LINE_2_INDEX + index) - FONT_SIZE - 1, WIDTH_DISPLAY - ALIGN_OFFSET, FONT_SIZE + 2);
						u8g2_SetDrawColor(&u8g2Handle, STR_WHITE_COLOR);
						drawRightLine(LINE_2_INDEX + i, strOptionSetScene[page*NUM_OPTION_ONE_SCENE + i]);
						u8g2_SetDrawColor(&u8g2Handle, STR_BLACK_COLOR);
				} else {
						drawRightLine(LINE_2_INDEX + i, strOptionSetScene[page*NUM_OPTION_ONE_SCENE + i]);
				}
		}
}

/**
* @ ID Device Setting Scene
**/
static void drawIdDeviceSet(evt_button_t nEventButton) {
	
		if(toggleBuffer == 2 && nEventButton != RELEASE_BUTTON) {
				toggleBuffer = 0xFF;
		}
		if(nEventButton == ENTER_BUTTON) {
				if(ptrIndex == (NUM_ID_DEVICE - 1)) {
						
						cancel_timer(loopSettingSceneProcess);
						sceneConfirm = sceneIndex;
						sceneIndex = CONFIRM_SETTING_SCENE;
						drawSceneIndex(NULL);
						return;
				} else {
						toggleBuffer = 0xFF;
						ptrIndex++;
				}
		} else if(nEventButton == EXIT_BUTTON){
				if(ptrIndex == 0) {
					
						cancel_timer(loopSettingSceneProcess);
						sceneIndex -= (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE + 1);
						// restore parameter token
						restoreTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
						drawSceneIndex(NULL);
						return;
				} else {
						toggleBuffer = 0xFF;
						ptrIndex--;
				}
		} else if(nEventButton == UP_BUTTON || nEventButton == DOWN_BUTTON) {
			
				cancel_timer(loopSettingSceneProcess);
				start_timer(TIME_LOOP_LOGIN_SETTING, loopSettingSceneProcess, NULL);
				parameterToken[TOKEN_ID][ptrIndex] = getValueButton(parameterToken[TOKEN_ID][ptrIndex], nEventButton);
		}
		char bufferStr[NUM_ID_DEVICE + 2];
		bufferStr[0] = ' ';
		bufferStr[NUM_ID_DEVICE + 1] = ' ';
		for(uint8_t i = 0; i < NUM_ID_DEVICE; i++) {
				bufferStr[i + 1] = parameterToken[TOKEN_ID][i] + OFFSET_HEX_TO_STR;
		}
		if(nEventButton == RELEASE_BUTTON && toggleBuffer != 2) {
				toggleBuffer = ~toggleBuffer;
				if(!toggleBuffer) {
						bufferStr[ptrIndex + 1] = ' ';
				}
		}
		u8g2_FirstPage(&u8g2Handle);
		do {
				drawRightLine(LINE_1_INDEX, "1.SET ID DEVICE");
				drawCenterLine(LINE_2_INDEX, bufferStr);
		} while(u8g2_NextPage(&u8g2Handle));
}

/**
* @ Network Set Scene
**/
static void drawNetworkSet(evt_button_t nEventButton) {
		// nhan su kien EXIT_BUTTON, ENTER_BUTTON, UP_BUTTON, DOWN_BUTTON
		if(toggleBuffer == 2 && nEventButton != RELEASE_BUTTON) {
				toggleBuffer = 0xFF;
		}
		if(nEventButton == ENTER_BUTTON) {
				if(ptrIndex == (NUM_PORT - 1)) {
						
						cancel_timer(loopSettingSceneProcess);
						sceneConfirm = sceneIndex;
						sceneIndex = CONFIRM_SETTING_SCENE;
						drawSceneIndex(NULL);
						return;
				} else {
						toggleBuffer = 0xFF;
						ptrIndex++;
				}
		} else if(nEventButton == EXIT_BUTTON){
				if(ptrIndex == 0) {
					
						cancel_timer(loopSettingSceneProcess);
						sceneIndex -= (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE + 1);
						restoreTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
						drawSceneIndex(NULL);
						return;
				} else {
						toggleBuffer = 0xFF;
						ptrIndex--;
				}
		} else if(nEventButton == UP_BUTTON || nEventButton == DOWN_BUTTON) {
				cancel_timer(loopSettingSceneProcess);
				start_timer(TIME_LOOP_LOGIN_SETTING, loopSettingSceneProcess, NULL);
				parameterToken[TOKEN_PORT][ptrIndex] = getValueButton(parameterToken[TOKEN_PORT][ptrIndex], nEventButton);
		}
		char bufferStr[NUM_PORT];
		for(uint8_t i = 0; i < NUM_PORT; i++) {
				bufferStr[i] = parameterToken[TOKEN_PORT][i] + OFFSET_HEX_TO_STR;
		}
		if(nEventButton == RELEASE_BUTTON && toggleBuffer != 2) {
				toggleBuffer = ~toggleBuffer;
				if(!toggleBuffer) {
						bufferStr[ptrIndex] = ' ';
				}
		}
		u8g2_FirstPage(&u8g2Handle);
		do {
				drawRightLine(LINE_1_INDEX, "3.SET NETWORK");
				char buffer[BUF_DRAW_LEN] = "PORT : ";
				strcat(buffer, bufferStr);
				drawRightLine(LINE_2_INDEX, buffer);
		} while(u8g2_NextPage(&u8g2Handle));
}

/**
* @ Draw set comm
**/
static void drawCommSet(evt_button_t nEventButton) {
		
		cancel_timer(loopSettingSceneProcess);
		if(nEventButton == ENTER_BUTTON) {
			
				sceneConfirm = sceneIndex;
				sceneIndex = CONFIRM_SETTING_SCENE;
				drawSceneIndex(NULL);
				return;
		} else if(nEventButton == EXIT_BUTTON){
			
				sceneIndex -= (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE + 1);
				restoreTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
				drawSceneIndex(NULL);
				return;
		} else if(nEventButton == UP_BUTTON || nEventButton == DOWN_BUTTON) {
				
				parameterToken[TOKEN_MODE][0] = parameterToken[TOKEN_MODE][0] ? 0 : 1;
		}
		u8g2_FirstPage(&u8g2Handle);
		do {
				drawRightLine(LINE_1_INDEX, "4.SET COMM");
				if(parameterToken[TOKEN_MODE][0])
						drawCenterLine(LINE_2_INDEX, "ETHERNET");
				else
						drawCenterLine(LINE_2_INDEX, "3G/4G");
		} while(u8g2_NextPage(&u8g2Handle));
}

static void drawAlarmTempSet(evt_button_t nEventButton) {
		
		if(toggleBuffer == 2 && nEventButton != RELEASE_BUTTON) {
				toggleBuffer = 0xFF;
		}
		if(nEventButton == ENTER_BUTTON) {
        
        if(ptrIndex == 1) {
            cancel_timer(loopSettingSceneProcess);
            sceneConfirm = sceneIndex;
            sceneIndex = CONFIRM_SETTING_SCENE;
            drawSceneIndex(NULL);
            return;
        } else {
            toggleBuffer = 0xFF;
						ptrIndex++;
        }
		} else if(nEventButton == EXIT_BUTTON){
        if(ptrIndex == 0) {
            cancel_timer(loopSettingSceneProcess);
            sceneIndex -= (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE + 1);
            restoreTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
            drawSceneIndex(NULL);
            return;
        } else {
            toggleBuffer = 0xFF;
						ptrIndex--;
        }
		} else if(nEventButton == UP_BUTTON || nEventButton == DOWN_BUTTON) {
				cancel_timer(loopSettingSceneProcess);
				start_timer(TIME_LOOP_LOGIN_SETTING, loopSettingSceneProcess, NULL);
        uint16_t nData = (parameterToken[TOKEN_TEMP_RF + ptrIndex][0] << 8) | (parameterToken[TOKEN_TEMP_RF + ptrIndex][1]);
        if(nEventButton == UP_BUTTON && nData < 1500) {
            nData += 5;
        } else if(nData >= 5){
            nData -= 5;
        }
				parameterToken[TOKEN_TEMP_RF + ptrIndex][0] = nData >> 8;
        parameterToken[TOKEN_TEMP_RF + ptrIndex][1] = nData;
		}
    char bufferTemp[10] = {0};
    char bufferDelta[10] = {0};
    uint16_t nTemp = (parameterToken[TOKEN_TEMP_RF][0] << 8) | (parameterToken[TOKEN_TEMP_RF][1]);
    uint16_t nDelta = (parameterToken[TOKEN_DELTA_RF][0] << 8) | (parameterToken[TOKEN_DELTA_RF][1]);
		int lenTemp = snprintf(bufferTemp, 10, "%.1f", (float)nTemp / 10.0);
    int lenDelta = snprintf(bufferDelta, 10, "%.1f", (float)nDelta / 10.0);
		if(nEventButton == RELEASE_BUTTON && toggleBuffer != 2) {
				toggleBuffer = ~toggleBuffer;
				if(!toggleBuffer && ptrIndex == 0) {
          
						memset(bufferTemp, ' ', lenTemp);
            bufferTemp[lenTemp] = '\0';
				} else if(!toggleBuffer && ptrIndex == 1) {
          
            memset(bufferDelta, ' ', lenDelta);
            bufferDelta[lenDelta] = '\0';
        }
		}
		u8g2_FirstPage(&u8g2Handle);
		do {
				drawRightLine(LINE_1_INDEX, "5.SET ALARM TEMP");
				char buffer[BUF_DRAW_LEN] = "TEMPERATURE: ";
				strcat(buffer, bufferTemp);
        strcat(buffer, "°C");
				drawRightLine(LINE_2_INDEX, buffer);
      	char buffer_2[BUF_DRAW_LEN] = "DELTA: ";
				strcat(buffer_2, bufferDelta);
        strcat(buffer_2, "°C");
				drawRightLine(LINE_3_INDEX, buffer_2);
		} while(u8g2_NextPage(&u8g2Handle));
}

/**
* @ Draw Password Set Scene
**/
static void drawPasswordSet(evt_button_t nEventButton) {
	
// nhan su kien EXIT_BUTTON, ENTER_BUTTON, UP_BUTTON, DOWN_BUTTON
		if(toggleBuffer == 2 && nEventButton != RELEASE_BUTTON) {
				toggleBuffer = 0xFF;
		}
		if(nEventButton == ENTER_BUTTON) {
				if(ptrIndex == (NUM_PASSWORD - 1)) {
						
						cancel_timer(loopSettingSceneProcess);
						sceneConfirm = sceneIndex;
						sceneIndex = CONFIRM_SETTING_SCENE;
						drawSceneIndex(NULL);
						return;
				} else {
						toggleBuffer = 0xFF;
						ptrIndex++;
				}
		} else if(nEventButton == EXIT_BUTTON){
				if(ptrIndex == 0) {
					
						cancel_timer(loopSettingSceneProcess);
						sceneIndex -= (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE + 1);
						restoreTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
						drawSceneIndex(NULL);
						return;
				} else {
						toggleBuffer = 0xFF;
						ptrIndex--;
				}
		} else if(nEventButton == UP_BUTTON || nEventButton == DOWN_BUTTON) {
			
				cancel_timer(loopSettingSceneProcess);
				start_timer(TIME_LOOP_LOGIN_SETTING, loopSettingSceneProcess, NULL);
				parameterToken[TOKEN_PASSWORD][ptrIndex] = getValueButton(parameterToken[TOKEN_PASSWORD][ptrIndex], nEventButton);
		}
		char bufferStr[NUM_PASSWORD];
		for(uint8_t i = 0; i < NUM_PASSWORD; i++) {
				bufferStr[i] = parameterToken[TOKEN_PASSWORD][i] + OFFSET_HEX_TO_STR;
		}
		if(nEventButton == RELEASE_BUTTON && toggleBuffer != 2) {
				toggleBuffer = ~toggleBuffer;
				if(!toggleBuffer) {
						bufferStr[ptrIndex] = ' ';
				}
		}
		u8g2_FirstPage(&u8g2Handle);
		do {
				drawRightLine(LINE_1_INDEX, "6.SET PASSWORD");
				char buffer[BUF_DRAW_LEN];
				snprintf(buffer, sizeof(buffer), "NEW PASS : %c %c %c %c", bufferStr[0], bufferStr[1], bufferStr[2], bufferStr[3]);
				drawRightLine(LINE_2_INDEX, buffer);
		} while(u8g2_NextPage(&u8g2Handle));		
}

/**
* @ Back last confirm scene
**/
void drawLastConfirmScene(evt_button_t nEventButton) {
		
		uint8_t nIndexObject = (uint8_t)(sceneConfirm - ID_DEVICE_CHANGE_SCENE);
		if(nIndexObject < NUM_OBJECT_CHANGE) {
				
				u8g2_FirstPage(&u8g2Handle);
				do {
						drawCenterLine(LINE_2_INDEX, strObjectChange[nIndexObject]);
						if(nEventButton == ENTER_BUTTON) {
								
								drawCenterLine(LINE_3_INDEX, "changed");
								if(ID_DEVICE_CHANGE_SCENE <= sceneConfirm && sceneConfirm <= PASSWORD_CHANGE_SCENE) {
										 
										writeTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
                    if(sceneConfirm == ALARM_TEMP_CHANGE_SCENE) {
                        reInitTempAlarmRF();
                    }
								}
						} else if(nEventButton == EXIT_BUTTON) {
									
								drawCenterLine(LINE_3_INDEX, "NOT changed");
								if(ID_DEVICE_CHANGE_SCENE <= sceneConfirm && sceneConfirm <= PASSWORD_CHANGE_SCENE) {
										 
										restoreTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
								}
						}
				} while(u8g2_NextPage(&u8g2Handle));
		}
		sceneIndex = sceneConfirm - (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE + 1);
		start_timer(TIME_CHANGE_SCENE_DFT, drawSceneIndex, NULL);
}

/**
* @ Scene after confirm reset to factory
**/
void drawAfterConfigDataScene(evt_button_t nEventButton) {
    
    uint8_t cancelRebootScene = false;
		u8g2_FirstPage(&u8g2Handle);
		do {
				if(sceneConfirm == CLEAR_DATABASE_SCENE)
						drawCenterLine(LINE_2_INDEX, "Clear DB");
				else if(sceneConfirm == REBOOT_SCENE) {
						drawCenterLine(LINE_2_INDEX, "Reboot");
				} else {
						drawCenterLine(LINE_2_INDEX, "Factory reset");
				}
				if(nEventButton == EXIT_BUTTON) {
						drawCenterLine(LINE_3_INDEX, "CANCELED");
            cancelRebootScene = true;
				} else if(nEventButton == ENTER_BUTTON) {
						drawCenterLine(LINE_3_INDEX, "COMPLETED");
						if(sceneConfirm == CLEAR_DATABASE_SCENE)
								resetRegisterLCD();
						else if(sceneConfirm == REBOOT_SCENE) {
                offBacklight(NULL);
								start_timer(1000, rebootDevice, NULL);
						} else {
                // Reset parameter
								initDftParameter(NULL);
								writeTokenFlash(&parameterToken[0][0], MAX_TOKEN_LEN * NUM_TOKEN);
						}
				}
		} while(u8g2_NextPage(&u8g2Handle));
		sceneIndex = sceneConfirm;
    if(sceneConfirm != REBOOT_SCENE || cancelRebootScene == true) {
        start_timer(TIME_CHANGE_SCENE_DFT, drawSceneIndex, NULL);
    }
}

void initVariableChangeScene(void * pData) {
	
		(void)pData;
		ptrIndex = 0;
		toggleBuffer = 2;
}


/* Get height line index */
static uint8_t getHeightLine(line_index_t nIndexLine) {
	
		uint8_t offsetLine = (HEIGHT_DISPLAY - MAX_LINE*FONT_SIZE)/(MAX_LINE + 1) + FONT_SIZE;
		return (nIndexLine + 1)*offsetLine;

}

/* Get Value when up/ down button : 0 - 9 */
static uint8_t getValueButton(uint8_t nValue, evt_button_t nEventButton) {
	
		if(nEventButton == UP_BUTTON) {
				if(nValue == 9)
						return 0;
				else
						return ++nValue;
		} else if(nEventButton == DOWN_BUTTON) {
				if(nValue == 0)
						return 9;
				else
						return --nValue;
		}
		return nValue;
}

/** Convert hex to float */
static float uint32ToFloat(uint32_t nData) {
	
    float result;
    memcpy(&result, &nData, sizeof(float));
    return result;	
}

