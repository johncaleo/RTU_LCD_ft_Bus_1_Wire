#include "gpio.h"
/**
 *******************************************************************************
 * @brief	    To initial GPIO.
 * @details     
 * @return      
 * @exception   No
 * @note
 * @par         Example
 * @code
 * @endcode
 *******************************************************************************
 */
void MX_GPIO_Init(void)
{
	GPIO_InitTypeDef        PINX_InitStruct;

	// clock enable
	__DRV_CSC_GPIOA_CLK_ENABLE();
	__DRV_CSC_GPIOB_CLK_ENABLE();
	__DRV_CSC_GPIOC_CLK_ENABLE();
	__DRV_CSC_GPIOD_CLK_ENABLE();
	//__DRV_CSC_GPIOE_CLK_ENABLE();
	
	// LED STT
	PINX_InitStruct.Mode		   			= GPIO_MODE_PUSHPULL_O;
	PINX_InitStruct.Pull          	= GPIO_NOPULLUP;
	PINX_InitStruct.Speed          	= GPIO_SPEED_LOW;
	PINX_InitStruct.OUTDrive       	= GPIO_OUTDRIVE_LEVEL0;
	PINX_InitStruct.FilterDivider  	= GPIO_FILTERDIVIDER_BYPASS;
	PINX_InitStruct.Inverse        	= GPIO_INVERSE_DISABLE;
	PINX_InitStruct.Alternate 			= 0;
	MID_GPIO_Pin_Init(LED_STT1_STRUCT, &PINX_InitStruct);
	MID_GPIO_Pin_Init(LED_STT2_STRUCT, &PINX_InitStruct);
  LED_STT1_PIN = 0;
  
  MID_GPIO_Pin_Init(DATA_OUT1_STRUCT, &PINX_InitStruct);
  MID_GPIO_Pin_Init(DATA_OUT2_STRUCT, &PINX_InitStruct);
  MID_GPIO_Pin_Init(DATA_OUT3_STRUCT, &PINX_InitStruct);
  MID_GPIO_Pin_Init(DATA_OUT4_STRUCT, &PINX_InitStruct);
  DATA_OUT1_PIN = 0;
  DATA_OUT2_PIN = 0;
  DATA_OUT3_PIN = 0;
  DATA_OUT4_PIN = 0;
//  NhatTV comment init Pin control RS485
//	MID_GPIO_Pin_Init(RS485_DIR_STRUCT, &PINX_InitStruct);
//	MID_GPIO_Pin_Init(RS485_SAVLE_DIR_STRUCT, &PINX_InitStruct);
//	MID_GPIO_Pin_Init(RS485_FWD_DIR_STRUCT, &PINX_InitStruct);
//  RS485_DIR_PIN = 0;
//	RS485_SLAVE_DIR_PIN = 0;
//	RS485_FWD_DIR_PIN = 0;
	// BUTTON - INPUT
	PINX_InitStruct.Mode		   			= GPIO_MODE_DIGITAL_I;
	PINX_InitStruct.Pull          	= GPIO_PULLUP;
	PINX_InitStruct.Speed           = GPIO_SPEED_LOW;
	PINX_InitStruct.FilterDivider  	= GPIO_FILTERDIVIDER_BYPASS;
	PINX_InitStruct.Inverse        	= GPIO_INVERSE_DISABLE;
	PINX_InitStruct.Alternate 			= 0;
	MID_GPIO_Pin_Init(DATA_IN1_STRUCT, &PINX_InitStruct);
	MID_GPIO_Pin_Init(DATA_IN2_STRUCT, &PINX_InitStruct);
	MID_GPIO_Pin_Init(DATA_IN3_STRUCT, &PINX_InitStruct);
  MID_GPIO_Pin_Init(DATA_IN4_STRUCT, &PINX_InitStruct);
	MID_GPIO_Pin_Init(DATA_IN5_STRUCT, &PINX_InitStruct);
	MID_GPIO_Pin_Init(DATA_IN6_STRUCT, &PINX_InitStruct);
  //MID_GPIO_Pin_Init(PINB(8), &PINX_InitStruct);
}

/**
* @ GPIO Init Output
**/
void initOutputGPIO(Pin_Struct* PINX, uint32_t GPIO_Pin) {
	
		GPIO_InitTypeDef PINX_InitStruct;
		PINX_InitStruct.Mode		   			= GPIO_MODE_PUSHPULL_O;
		PINX_InitStruct.Pull          	= GPIO_NOPULLUP;
		PINX_InitStruct.Speed          	= GPIO_SPEED_HIGH;
		PINX_InitStruct.OUTDrive       	= GPIO_OUTDRIVE_LEVEL0;
		PINX_InitStruct.FilterDivider  	= GPIO_FILTERDIVIDER_BYPASS;
		PINX_InitStruct.Inverse        	= GPIO_INVERSE_DISABLE;
		PINX_InitStruct.Alternate 			= 0;
		MID_GPIO_Pin_Init(PINX, &PINX_InitStruct);
}

/**
* @ GPIO Init AFS Funstions
**/
void initPinAFS(Pin_Struct* PINX, uint32_t GPIO_Pin, uint8_t AFS) {
	
		GPIO_InitTypeDef PINX_InitStruct;
		PINX_InitStruct.Mode		   			= GPIO_MODE_PUSHPULL_O;
		PINX_InitStruct.Pull          	= GPIO_NOPULLUP;
		PINX_InitStruct.Speed          	= GPIO_SPEED_HIGH;
		PINX_InitStruct.OUTDrive       	= GPIO_OUTDRIVE_LEVEL0;
		PINX_InitStruct.FilterDivider  	= GPIO_FILTERDIVIDER_BYPASS;
		PINX_InitStruct.Inverse        	= GPIO_INVERSE_DISABLE;
		PINX_InitStruct.Alternate 			= AFS;
		MID_GPIO_Pin_Init(PINX, &PINX_InitStruct);
}

/**
* @ GPIO Init Input
**/
void initInputGPIO(Pin_Struct* PINX, uint32_t GPIO_Pin) {
	
		GPIO_InitTypeDef PINX_InitStruct;
		PINX_InitStruct.Mode		   			= GPIO_MODE_DIGITAL_I;
		PINX_InitStruct.Pull          	= GPIO_PULLUP;
		PINX_InitStruct.Speed          	= GPIO_SPEED_HIGH;
		PINX_InitStruct.FilterDivider  	= GPIO_FILTERDIVIDER_BYPASS;
		PINX_InitStruct.Inverse        	= GPIO_INVERSE_DISABLE;
		PINX_InitStruct.Alternate 			= 0;
		MID_GPIO_Pin_Init(PINX, &PINX_InitStruct);
}

/**
* @ Get state Pin
**/
uint8_t getStatePin(GPIO_Struct* GPIOX, uint32_t GPIO_Pin) {
  
    uint16_t nBuffer = GPIOX->IN.H[0];
    return (nBuffer >> GPIO_Pin) & 0x01;
}

/**
* @ Get state Port
**/
uint16_t getStatePort(GPIO_Struct* GPIOX) {
  
    return GPIOX->IN.H[0];
}
