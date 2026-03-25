/*
 * lcd_display.h
 *
 *  Created on: 26 thg 11, 2024
 *      Author: NhatTV
 */

#ifndef __LCD_DISPLAY_H
#define __LCD_DISPLAY_H
#include "u8g2.h"


// Menu selection index
#define NUMBER_MENU_OPTIONS				13
#define CHANNEL_1_INDEX						0
#define TEMP_SENSOR_INDEX					9
#define MBA_INDEX									10
#define MCCB_INDEX								11

#define SELECTION_SETTING_INDEX		    12
#define NUMBER_CHANNEL_ONE_PAGE		    3

#define DATA_REG_EMPTY								0xFFFFFFFF

#define TIME_FOR_AUTO_SCENE						15000 // ms
#define TIME_LOOP_LOGIN_SETTING				400   // ms
#define TIME_CHANGE_SCENE_DFT					700   // ms
#define TIME_START_SCENE							2500  // ms
#define TIME_LOOP_AUTO_SCENE					5000  // ms
#define TIME_OFF_BAKCLIGHT            30000 // ms

typedef enum _scene_index_t {
	
		START_SCENE = 0,
		MENU_OPTIONS_SCENE,
		CHANNEL_1_SCENE,
		CHANNEL_2_SCENE,
		CHANNEL_3_SCENE,
		CHANNEL_4_SCENE,
		CHANNEL_5_SCENE,
		CHANNEL_6_SCENE,
		CHANNEL_7_SCENE,
		CHANNEL_8_SCENE,
		CHANNEL_9_SCENE,
		TEMP_SENSOR_SCENE,
		MBA_SCENE,
		MCCB_SCENE,
    
		LOGIN_SETTING_SCENE,
		PASSWORD_INCORRECT_SCENE,
		
		ID_DEVICE_SET_SCENE,
		PROPERTIES_SET_SCENE,
		NETWORK_SET_SCENE,
		COMM_SET_SCENE,
    ALARM_TEMP_SCENE,
		PASSWORD_SET_SCENE,
		CLEAR_DATABASE_SCENE,
		REBOOT_SCENE,
		RESET_FACTORY_SCENE,
		
		ID_DEVICE_CHANGE_SCENE,
		PROPERTIES_CHANGE_SCENE,
		NETWORK_CHANGE_SCENE,
		COMM_CHANGE_SCENE,
    ALARM_TEMP_CHANGE_SCENE,
		PASSWORD_CHANGE_SCENE,
		CONFIRM_CONFIG_DATA_SCENE,		
		CONFIRM_SETTING_SCENE,

}	scene_index_t;

typedef enum _type_data_channel_t {
	
		DATA_VOLTAGE = 0,
		DATA_CURRENT,
		DATA_ENERGY,
} type_data_channel_t;

typedef enum _line_index_t {
	
		LINE_1_INDEX = 0,
		LINE_2_INDEX,
		LINE_3_INDEX,
		LINE_4_INDEX
}	line_index_t;

typedef enum _evt_button_t {
	
		RELEASE_BUTTON = 0,
		EXIT_BUTTON,
		DOWN_BUTTON,
		UP_BUTTON,
		ENTER_BUTTON
} evt_button_t;

typedef void (*callback_t)(evt_button_t);

extern scene_index_t sceneIndex;
extern scene_index_t sceneConfirm;

void initLCD(void * pData);
void goToMenuOptions(void * pData);
void drawSceneIndex(void * pData);
void drawCenterLine(line_index_t nIndexLine, const char * pData);
void drawRightLine(line_index_t nIndexLine, const char * pData);
void drawLeftLine(line_index_t nIndexLine, const char * pData);
void drawLeftLine_2(line_index_t nIndexLine, const char * pData);
void drawRightCenterLine(line_index_t nIndexLine, const char * pData);
void drawValueRightLine(line_index_t nIndexLine, const char * prefix, uint32_t nValue, const char * suffix);
void drawCosRightCenterLine(line_index_t nIndexLine, const char * prefix, float nValue);
void drawValueLineFree(line_index_t nIndexLine, uint8_t isLeft, const char * prefix, const char * pValue, const char * suffix);
void drawEnergyRightLine(line_index_t nIndexLine, const char * prefix, uint32_t nValue, const char * suffix);

void changeMenuOptions(evt_button_t nEventButton);
void loopAutoSwitchScene(void * pData);
void changeTypeChannel(evt_button_t nEventButton);
void changeChannelSensor(evt_button_t nEventButton);
void loopSettingSceneProcess(void * pData);
void drawLoginScene(evt_button_t nEventButton);
void drawChangeScene(evt_button_t nEventButton);
void drawLastConfirmScene(evt_button_t nEventButton);
void drawAfterConfigDataScene(evt_button_t nEventButton);
void initVariableChangeScene(void * pData);
#endif
