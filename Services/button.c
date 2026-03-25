/*
 * button.c
 *
 *  Created on: 22 thg 1, 2025
 *      Author: NhatTV
 */
 
#include "button.h"
#include "gpio.h"
#include "timer_process.h"
#include "lcd_display.h"
#include "lcd_gpio.h"
#include "urt.h"

#define TIME_SAMPLE_BUTTON        10  // ms
#define TIME_PUSH_BUTTON          15  // ms
#define TIME_HOLD_BUTTON          300 // ms
#define TIME_HOLD_SAMPLE          100 // ms

#define BUTTON_EVENT_COUNT        2   // 2 events : PUSH - RELEASE
#define BUTTON_PUSH_EVENT         0   
#define BUTTON_RELEASE_EVENT      1

#define BTN_UP_PIN                7
#define BTN_EXIT_PIN              8 
#define BTN_DOWN_PIN              9
#define BTN_ENTER_PIN             10

#define BTN_STRUCT(_index)        PINA(_index)
#define BTN_BASE                  GPIOA

#define MARK_BUTTON_UP            0
#define MARK_BUTTON_EXIT          1
#define MARK_BUTTON_DOWN          2
#define MARK_BUTTON_ENTER         3

static void(*buttonEventsCallback[BUTTON_EVENT_COUNT])(void* pData) = {NULL};
static uint8_t maskButton = 0x0F;
static uint8_t lastMaskButton = 0x0F;
static uint8_t eventsButton = 0x0F; // RELEASE EVENT (value bit = 1), PUSH_EVENT (value bit = 0)
static uint8_t bufferButtonIndex;

static uint8_t statePulseSensor = 1;
static uint8_t countPulseSensor = 0;
static uint8_t count = 0;
static uint32_t dataPulse = 0;

static void getButtonEvents(void * pData);
static void setButtonEvents(uint8_t nEvent, uint8_t nMask);
static void registerButtonCallback(uint8_t nEvent, void(*callback)(void * arg));
static void buttonReleaseProcess(void* pData);
static void buttonPushProcess(void* pData);
static void buttonPushHandle(void * pData);
static void buttonHoldHandle(void * pData);
/**********************************************************************/

/**
* @ Init Button LCD
**/
void initButtonDriver(void * pData) {
  
    initInputGPIO(BTN_STRUCT(BTN_EXIT_PIN),  BTN_EXIT_PIN);
    initInputGPIO(BTN_STRUCT(BTN_UP_PIN),    BTN_UP_PIN);
    initInputGPIO(BTN_STRUCT(BTN_DOWN_PIN),  BTN_DOWN_PIN);
    initInputGPIO(BTN_STRUCT(BTN_ENTER_PIN), BTN_ENTER_PIN);
    registerButtonCallback(BUTTON_RELEASE_EVENT, buttonReleaseProcess);
    registerButtonCallback(BUTTON_PUSH_EVENT, buttonPushProcess);
    getButtonEvents(NULL);
}

static void getButtonEvents(void * pData) {
    
    (void)pData;
    uint8_t pushEvents = 0x00;
    uint8_t releaseEvents = 0x00;
    start_timer(TIME_SAMPLE_BUTTON, getButtonEvents, NULL);
    lastMaskButton = maskButton;
    maskButton = (getStatePort(BTN_BASE) >> BTN_UP_PIN) & 0x0F;
    
    pushEvents = (lastMaskButton ^ maskButton) & lastMaskButton;
    releaseEvents = (lastMaskButton ^ maskButton) & maskButton;
    
    if(pushEvents) {
        setButtonEvents(BUTTON_PUSH_EVENT, pushEvents);
    }
    if(releaseEvents) {
        setButtonEvents(BUTTON_RELEASE_EVENT, releaseEvents);
    }
}

static void setButtonEvents(uint8_t nEvent, uint8_t nMask) {
  
    if(nEvent < BUTTON_EVENT_COUNT) {
        if(buttonEventsCallback[nEvent] != NULL) {
            buttonEventsCallback[nEvent](&nMask);
        }
    }
}

static void registerButtonCallback(uint8_t nEvent, void(*callback)(void * arg)) {
  
    if(nEvent < BUTTON_EVENT_COUNT)
        buttonEventsCallback[nEvent] = callback;
}

static void buttonReleaseProcess(void* pData) {
    
    uint8_t releaseEvents = *((uint8_t *)pData);
    eventsButton |= releaseEvents;
    cancel_timer(buttonPushHandle);
    cancel_timer(buttonHoldHandle);
}

static void buttonPushProcess(void* pData) {

    uint8_t pushEvents = *((uint8_t *)pData);
    eventsButton &= ~pushEvents;
    
    if((pushEvents >> MARK_BUTTON_UP) & 0x01) {

        bufferButtonIndex = MARK_BUTTON_UP;
        start_timer(TIME_PUSH_BUTTON, buttonPushHandle, (uint8_t *)(&bufferButtonIndex));
    } else if((pushEvents >> MARK_BUTTON_EXIT) & 0x01) {
      
        bufferButtonIndex = MARK_BUTTON_EXIT;
        start_timer(TIME_PUSH_BUTTON, buttonPushHandle, (uint8_t *)(&bufferButtonIndex));
    }else if((pushEvents >> MARK_BUTTON_DOWN) & 0x01) {
      
        bufferButtonIndex = MARK_BUTTON_DOWN;
        start_timer(TIME_PUSH_BUTTON, buttonPushHandle, (uint8_t *)(&bufferButtonIndex));      
    } else if((pushEvents >> MARK_BUTTON_ENTER) & 0x01) {
      
        bufferButtonIndex = MARK_BUTTON_ENTER;
        start_timer(TIME_PUSH_BUTTON, buttonPushHandle, (uint8_t *)(&bufferButtonIndex));      
    }
}

static void buttonPushHandle(void * pData) {
    
    uint8_t buttonIndex = *((uint8_t *)pData);
    cancel_timer(loopAutoSwitchScene);
		start_timer(TIME_FOR_AUTO_SCENE, loopAutoSwitchScene, NULL);
    onBacklight(NULL);
    cancel_timer(offBacklight);
    start_timer(TIME_OFF_BAKCLIGHT, offBacklight, NULL);
		switch(buttonIndex) {
			
				case MARK_BUTTON_EXIT : {
						if(sceneIndex == START_SCENE) {
							
								cancel_timer(goToMenuOptions);
								goToMenuOptions(NULL);
						} else if(sceneIndex == MENU_OPTIONS_SCENE) {
							
								
						} else if(sceneIndex >= CHANNEL_1_SCENE && sceneIndex <= MCCB_SCENE) {
								
								sceneIndex = MENU_OPTIONS_SCENE;
								drawSceneIndex(NULL);
						} else if(sceneIndex == LOGIN_SETTING_SCENE) {
							
								cancel_timer(loopSettingSceneProcess);
								sceneIndex = MENU_OPTIONS_SCENE;
								drawSceneIndex(NULL);
						} else if(sceneIndex >= ID_DEVICE_SET_SCENE && sceneIndex <= RESET_FACTORY_SCENE) {
								
								sceneIndex = MENU_OPTIONS_SCENE;
								drawSceneIndex(NULL);
						} else if(sceneIndex >= ID_DEVICE_CHANGE_SCENE && sceneIndex <= PASSWORD_CHANGE_SCENE) {
								
								drawChangeScene(EXIT_BUTTON);
						} else if(sceneIndex == CONFIRM_CONFIG_DATA_SCENE) {
							
								drawAfterConfigDataScene(EXIT_BUTTON);
						} else if(sceneIndex == CONFIRM_SETTING_SCENE) {
							
								drawLastConfirmScene(EXIT_BUTTON);
						}
				}
						
				break;
				
				case MARK_BUTTON_DOWN: {
						if(sceneIndex == START_SCENE) {
							
								cancel_timer(goToMenuOptions);
								goToMenuOptions(NULL);
						} else if(sceneIndex == MENU_OPTIONS_SCENE) {
							
								changeMenuOptions(DOWN_BUTTON);
						} else if(sceneIndex == TEMP_SENSOR_SCENE) {
								changeChannelSensor(DOWN_BUTTON);
						} else if(sceneIndex >= CHANNEL_1_SCENE && sceneIndex <= MCCB_INDEX) {
								
								changeTypeChannel(DOWN_BUTTON);
						} else if(sceneIndex == LOGIN_SETTING_SCENE) {
								drawLoginScene(DOWN_BUTTON);
						}	else if(sceneIndex >= ID_DEVICE_SET_SCENE && sceneIndex <= RESET_FACTORY_SCENE) {
								if(sceneIndex == RESET_FACTORY_SCENE) {
										sceneIndex = ID_DEVICE_SET_SCENE;
								} else {
										sceneIndex++;
								}
								drawSceneIndex(NULL);
						} else if(sceneIndex >= ID_DEVICE_CHANGE_SCENE && sceneIndex <= PASSWORD_CHANGE_SCENE) {
								drawChangeScene(DOWN_BUTTON);
						}
				}
				break;
				
				case MARK_BUTTON_UP: {
						
						if(sceneIndex == START_SCENE) {
							
								cancel_timer(goToMenuOptions);
								goToMenuOptions(NULL);
						} else if(sceneIndex == MENU_OPTIONS_SCENE) {
							
								changeMenuOptions(UP_BUTTON);
						} else if(sceneIndex == TEMP_SENSOR_SCENE) {
							
								changeChannelSensor(UP_BUTTON);
						} else if(sceneIndex >= CHANNEL_1_SCENE && sceneIndex <= MCCB_SCENE) {
								
								changeTypeChannel(UP_BUTTON);
						} else if(sceneIndex == LOGIN_SETTING_SCENE) {
							
								drawLoginScene(UP_BUTTON);
						}	else if(sceneIndex >= ID_DEVICE_SET_SCENE && sceneIndex <= RESET_FACTORY_SCENE) {
								if(sceneIndex == ID_DEVICE_SET_SCENE) {
										sceneIndex = RESET_FACTORY_SCENE;
								} else {
										sceneIndex--;
								}
								drawSceneIndex(NULL);
						} else if(sceneIndex >= ID_DEVICE_CHANGE_SCENE && sceneIndex <= PASSWORD_CHANGE_SCENE) {
								drawChangeScene(UP_BUTTON);
						}
				}
				break;
				
				case MARK_BUTTON_ENTER: {
						
						if(sceneIndex == START_SCENE) {
							
								cancel_timer(goToMenuOptions);
								goToMenuOptions(NULL);
						} else if(sceneIndex == MENU_OPTIONS_SCENE) {
								
								changeMenuOptions(ENTER_BUTTON);
						} else if(sceneIndex >= CHANNEL_1_SCENE && sceneIndex <= MCCB_SCENE) {
								// Nothing
						} else if(sceneIndex == LOGIN_SETTING_SCENE) {
								drawLoginScene(ENTER_BUTTON);
						} else if(sceneIndex >= ID_DEVICE_SET_SCENE && sceneIndex <= PASSWORD_SET_SCENE) {
								
								sceneIndex += (RESET_FACTORY_SCENE - ID_DEVICE_SET_SCENE + 1);
								initVariableChangeScene(NULL);
								loopSettingSceneProcess(NULL);
						} else if(sceneIndex >= CLEAR_DATABASE_SCENE && sceneIndex <= RESET_FACTORY_SCENE) {
								sceneConfirm = sceneIndex;
								sceneIndex = CONFIRM_CONFIG_DATA_SCENE;
								drawSceneIndex(NULL);
						} else if(sceneIndex >= ID_DEVICE_CHANGE_SCENE && sceneIndex <= PASSWORD_CHANGE_SCENE) {
								drawChangeScene(ENTER_BUTTON);
						} else if(sceneIndex == CONFIRM_CONFIG_DATA_SCENE) {
								drawAfterConfigDataScene(ENTER_BUTTON);
						} else if(sceneIndex == CONFIRM_SETTING_SCENE) {
								drawLastConfirmScene(ENTER_BUTTON);
						}
				}
				break;
				
				default :
				break;
		}
    start_timer(TIME_HOLD_BUTTON, buttonHoldHandle, pData);
}

static void buttonHoldHandle(void * pData) {
    
    uint8_t buttonIndex = *((uint8_t *)pData);
    switch(buttonIndex) {
      
        case MARK_BUTTON_UP :
            if(sceneIndex >= ID_DEVICE_CHANGE_SCENE && sceneIndex <= PASSWORD_CHANGE_SCENE) {
              
								drawChangeScene(UP_BUTTON);
						} else if(sceneIndex == LOGIN_SETTING_SCENE) {
                drawLoginScene(UP_BUTTON);
            }
        break;
        
        case MARK_BUTTON_DOWN :
            if(sceneIndex >= ID_DEVICE_CHANGE_SCENE && sceneIndex <= PASSWORD_CHANGE_SCENE) {
              
								drawChangeScene(DOWN_BUTTON);
						} else if(sceneIndex == LOGIN_SETTING_SCENE) {
                drawLoginScene(DOWN_BUTTON);
            }
        break;
    }
    start_timer(TIME_HOLD_SAMPLE, buttonHoldHandle, pData);
}
