#include "urt.h"
#include "gpio.h"
#include "control_urt.h"
#include "control_uart_rs485.h"
#include "control_uart_rf.h"
#include "control_uart_fi.h"
#include "control_uart_fw.h"
#include "lcd_serial.h"	// NhatTV add

URT_HandleTypeDef  mURT1,mURT0,mURT4,mURT2,mURT5, mURT6, mURT7;
static bool g_bFlagDebug = FALSE;

void MX_URT0_Init(void) // 
{
	  //_DRV_CSC_URT0_CLK_ENABLE();
    // ------------------------------------------------------------------------
    // 1.Initial GPIO of URT0
    // TX : PB2 - Push pull mode.
    // RX : PB3 - Open drain with internal pull up R.
    // ------------------------------------------------------------------------
    GPIO_InitTypeDef                PINX_InitStruct;
    PINX_InitStruct.Mode           = GPIO_MODE_OPENDRAIN_O;
    PINX_InitStruct.Pull           = GPIO_PULLUP;
    PINX_InitStruct.Speed          = GPIO_SPEED_LOW;
    PINX_InitStruct.OUTDrive       = GPIO_OUTDRIVE_LEVEL0;
    PINX_InitStruct.FilterDivider  = GPIO_FILTERDIVIDER_BYPASS;
    PINX_InitStruct.Inverse        = GPIO_INVERSE_DISABLE;
    PINX_InitStruct.Alternate      = 10;

    MID_GPIO_Pin_Init(PINB(3),&PINX_InitStruct);
    PINX_InitStruct.Mode           = GPIO_MODE_PUSHPULL_O;
    MID_GPIO_Pin_Init(PINB(2),&PINX_InitStruct);

    // ------------------------------------------------------------------------
    // 2.Initial URT1
    // ------------------------------------------------------------------------
    mURT0.Instance            =  URT0;
    mURT0.Init.BaudRate       =  9600;
    mURT0.Init.WordLength     =  UART_WORDLENGTH_8B;
    mURT0.Init.HWFlowCtrl     =  URT_HWCONTROL_NONE;
    mURT0.Init.Mode           =  URT_TX_RX;
    mURT0.Init.OneBitSampling =  URT_ONEBIT_SAMPLE_THREE;
    mURT0.Init.Parity         =  URT_PARITY_NO;
    mURT0.Init.StopBits       =  URT_STOPBIT_1_0;

    MID_URT_Init(&mURT0);

		SET_BIT(URT0->CR4.W, URT_CR4_RDAT_CLR_mask_w);
		SET_BIT(URT0->STA.W, (URT_FLAG_RHF | URT_FLAG_RX | URT_FLAG_FE | URT_FLAG_PE | URT_FLAG_NCE | URT_FLAG_ROVR));
		SET_BIT( URT0->INT.W , (URT_IT_ERR | URT_IT_RX ));
		__DRV_URT_CLEAR_FLAG( &mURT0 , 0xffff);
		
		NVIC_EnableIRQ( URT0_IRQn);
}

void MX_URT1_Init(void) // 
{
    // ------------------------------------------------------------------------
    // 1.Initial GPIO of URT1
    // TX : PB10 - Push pull mode.
    // RX : PB11 - Open drain with internal pull up R.
    // ------------------------------------------------------------------------
    GPIO_InitTypeDef        PINX_InitStruct;
    PINX_InitStruct.Mode           = GPIO_MODE_OPENDRAIN_O;
    PINX_InitStruct.Pull           = GPIO_PULLUP;
    PINX_InitStruct.Speed          = GPIO_SPEED_LOW;
    PINX_InitStruct.OUTDrive       = GPIO_OUTDRIVE_LEVEL0;
    PINX_InitStruct.FilterDivider  = GPIO_FILTERDIVIDER_BYPASS;
    PINX_InitStruct.Inverse        = GPIO_INVERSE_DISABLE;
    PINX_InitStruct.Alternate      = 7;

    MID_GPIO_Pin_Init(PINB(11),&PINX_InitStruct);
    PINX_InitStruct.Mode           = GPIO_MODE_PUSHPULL_O;
    MID_GPIO_Pin_Init(PINB(10),&PINX_InitStruct);

    // ------------------------------------------------------------------------
    // 2.Initial URT1
    // ------------------------------------------------------------------------
    mURT1.Instance            =  URT1;
    mURT1.Init.BaudRate       =  9600;
    mURT1.Init.WordLength     =  UART_WORDLENGTH_8B;
    mURT1.Init.HWFlowCtrl     =  URT_HWCONTROL_NONE;
    mURT1.Init.Mode           =  URT_TX_RX;
    mURT1.Init.OneBitSampling =  URT_ONEBIT_SAMPLE_THREE;
    mURT1.Init.Parity         =  URT_PARITY_NO;
    mURT1.Init.StopBits       =  URT_STOPBIT_1_0;

    MID_URT_Init(&mURT1);

    SET_BIT(URT1->CR4.W, URT_CR4_RDAT_CLR_mask_w);
    SET_BIT(URT1->STA.W, (URT_FLAG_RHF | URT_FLAG_RX | URT_FLAG_FE | URT_FLAG_PE | URT_FLAG_NCE | URT_FLAG_ROVR));
    SET_BIT( URT1->INT.W , (URT_IT_ERR | URT_IT_RX ));
    NVIC_EnableIRQ(URT123_IRQn);
}

void MX_URT4_Init(void) // UART RF
{
    // ------------------------------------------------------------------------
    // 1.Initial GPIO of URT1
    // TX : PB10 - Push pull mode.
    // RX : PB11 - Open drain with internal pull up R.
    // ------------------------------------------------------------------------
    GPIO_InitTypeDef               PINX_InitStruct;
    PINX_InitStruct.Mode           = GPIO_MODE_OPENDRAIN_O;
    PINX_InitStruct.Pull           = GPIO_PULLUP;
    PINX_InitStruct.Speed          = GPIO_SPEED_LOW;
    PINX_InitStruct.OUTDrive       = GPIO_OUTDRIVE_LEVEL0;
    PINX_InitStruct.FilterDivider  = GPIO_FILTERDIVIDER_BYPASS;
    PINX_InitStruct.Inverse        = GPIO_INVERSE_DISABLE;
    PINX_InitStruct.Alternate      = 11;

    MID_GPIO_Pin_Init(PINB(13),&PINX_InitStruct);
    PINX_InitStruct.Mode           = GPIO_MODE_PUSHPULL_O;
    MID_GPIO_Pin_Init(PINB(14),&PINX_InitStruct);

    // ------------------------------------------------------------------------
    // 2.Initial URT4
    // ------------------------------------------------------------------------
    mURT4.Instance            =  URT4;
    mURT4.Init.BaudRate       =  9600;
    mURT4.Init.WordLength     =  UART_WORDLENGTH_8B;
    mURT4.Init.HWFlowCtrl     =  URT_HWCONTROL_NONE;
    mURT4.Init.Mode           =  URT_TX_RX;
    mURT4.Init.OneBitSampling =  URT_ONEBIT_SAMPLE_THREE;
    mURT4.Init.Parity         =  URT_PARITY_NO;
    mURT4.Init.StopBits       =  URT_STOPBIT_1_0;

    MID_URT_Init(&mURT4);

    SET_BIT(URT4->CR4.W, URT_CR4_RDAT_CLR_mask_w);
    SET_BIT(URT4->STA.W, (URT_FLAG_RHF | URT_FLAG_RX | URT_FLAG_FE | URT_FLAG_PE | URT_FLAG_NCE | URT_FLAG_ROVR));
    SET_BIT( URT4->INT.W , (URT_IT_ERR | URT_IT_RX ));
    NVIC_EnableIRQ(URT4x_IRQn);
}

void MX_URT5_Init(uint32_t baudrate)
{
    // ------------------------------------------------------------------------
    // 1.Initial GPIO of URT1
    // TX : PC0 - Push pull mode.
    // RX : PC1 - Open drain with internal pull up R.
    // ------------------------------------------------------------------------
    GPIO_InitTypeDef               PINX_InitStruct;
    PINX_InitStruct.Mode           = GPIO_MODE_OPENDRAIN_O;
    PINX_InitStruct.Pull           = GPIO_PULLUP;
    PINX_InitStruct.Speed          = GPIO_SPEED_HIGH;
    PINX_InitStruct.OUTDrive       = GPIO_OUTDRIVE_LEVEL0;
    PINX_InitStruct.FilterDivider  = GPIO_FILTERDIVIDER_BYPASS;
    PINX_InitStruct.Inverse        = GPIO_INVERSE_DISABLE;
    PINX_InitStruct.Alternate      = 11;

    MID_GPIO_Pin_Init(PINC(1),&PINX_InitStruct);
    PINX_InitStruct.Mode           = GPIO_MODE_PUSHPULL_O;
    MID_GPIO_Pin_Init(PINC(0),&PINX_InitStruct);

    // ------------------------------------------------------------------------
    // 2.Initial URT5
    // ------------------------------------------------------------------------
    mURT5.Instance            =  URT5;
    mURT5.Init.BaudRate       =  baudrate;
    mURT5.Init.WordLength     =  UART_WORDLENGTH_8B;
    mURT5.Init.HWFlowCtrl     =  URT_HWCONTROL_NONE;
    mURT5.Init.Mode           =  URT_TX_RX;
    mURT5.Init.OneBitSampling =  URT_ONEBIT_SAMPLE_THREE;
    mURT5.Init.Parity         =  URT_PARITY_NO;
    mURT5.Init.StopBits       =  URT_STOPBIT_1_0;

    MID_URT_Init(&mURT5);

    SET_BIT(URT5->CR4.W, URT_CR4_RDAT_CLR_mask_w);
    SET_BIT(URT5->STA.W, (URT_FLAG_RHF | URT_FLAG_RX | URT_FLAG_FE | URT_FLAG_PE | URT_FLAG_NCE | URT_FLAG_ROVR));
    SET_BIT( URT5->INT.W , (URT_IT_ERR | URT_IT_RX ));
    NVIC_EnableIRQ(URT4x_IRQn);
}
void MX_URT2_Init(void)
{
	// ------------------------------------------------------------------------
	// 1.Initial GPIO
	// TX : PB6 - Push pull mode.
	// RX : PB7 - Open drain with internal pull up R. 
	// ------------------------------------------------------------------------
	GPIO_InitTypeDef        PINX_InitStruct;
	PINX_InitStruct.Mode           = GPIO_MODE_OPENDRAIN_O;
	PINX_InitStruct.Pull           = GPIO_PULLUP;
	PINX_InitStruct.Speed          = GPIO_SPEED_HIGH;
	PINX_InitStruct.OUTDrive       = GPIO_OUTDRIVE_LEVEL0;
	PINX_InitStruct.FilterDivider  = GPIO_FILTERDIVIDER_BYPASS;
	PINX_InitStruct.Inverse        = GPIO_INVERSE_DISABLE;
	PINX_InitStruct.Alternate      = 11;
	
	MID_GPIO_Pin_Init(PIND(3),&PINX_InitStruct);
	PINX_InitStruct.Mode           = GPIO_MODE_PUSHPULL_O;
	MID_GPIO_Pin_Init(PIND(2),&PINX_InitStruct);
	
	// ------------------------------------------------------------------------
	// 2.Initial URT
	// ------------------------------------------------------------------------
	mURT2.Instance            =  URT2;
	mURT2.Init.BaudRate       =  115200;                            
	mURT2.Init.WordLength     =  UART_WORDLENGTH_8B;
	mURT2.Init.HWFlowCtrl     =  URT_HWCONTROL_NONE;
	mURT2.Init.Mode           =  URT_TX_RX;
	mURT2.Init.OneBitSampling =  URT_ONEBIT_SAMPLE_THREE;
	mURT2.Init.Parity         =  URT_PARITY_NO;
	mURT2.Init.StopBits       =  URT_STOPBIT_1_0;
	
	MID_URT_Init(&mURT2);
	
	SET_BIT(URT2->CR4.W, URT_CR4_RDAT_CLR_mask_w);
	SET_BIT(URT2->STA.W, (URT_FLAG_RHF | URT_FLAG_RX | URT_FLAG_FE | URT_FLAG_PE | URT_FLAG_NCE | URT_FLAG_ROVR));
	SET_BIT( URT2->INT.W , (URT_IT_ERR | URT_IT_RX ));
	
	NVIC_EnableIRQ(URT123_IRQn);
}

/**
* @ UART Debug - NhatTV add
**/
void MX_URT6_Init(void)
{
	// ------------------------------------------------------------------------
	// 1.Initial GPIO
	// TX : PB0 - Push pull mode.
	// RX : PB1 - Open drain with internal pull up R. 
	// ------------------------------------------------------------------------
	GPIO_InitTypeDef PINX_InitStruct;
	PINX_InitStruct.Mode           = GPIO_MODE_OPENDRAIN_O;
	PINX_InitStruct.Pull           = GPIO_PULLUP;
	PINX_InitStruct.Speed          = GPIO_SPEED_HIGH;
	PINX_InitStruct.OUTDrive       = GPIO_OUTDRIVE_LEVEL0;
	PINX_InitStruct.FilterDivider  = GPIO_FILTERDIVIDER_BYPASS;
	PINX_InitStruct.Inverse        = GPIO_INVERSE_DISABLE;
	PINX_InitStruct.Alternate      = 11;
	
	MID_GPIO_Pin_Init(PINB(1), &PINX_InitStruct);
	PINX_InitStruct.Mode           = GPIO_MODE_PUSHPULL_O;
	MID_GPIO_Pin_Init(PINB(0), &PINX_InitStruct);
	
	// ------------------------------------------------------------------------
	// 2.Initial URT
	// ------------------------------------------------------------------------
	mURT6.Instance            =  URT6;
	mURT6.Init.BaudRate       =  9600;                            
	mURT6.Init.WordLength     =  UART_WORDLENGTH_8B;
	mURT6.Init.HWFlowCtrl     =  URT_HWCONTROL_NONE;
	mURT6.Init.Mode           =  URT_TX_RX;
	mURT6.Init.OneBitSampling =  URT_ONEBIT_SAMPLE_THREE;
	mURT6.Init.Parity         =  URT_PARITY_NO;
	mURT6.Init.StopBits       =  URT_STOPBIT_1_0;
	
	MID_URT_Init(&mURT6);
	
	SET_BIT(URT6->CR4.W, URT_CR4_RDAT_CLR_mask_w);
	SET_BIT(URT6->STA.W, (URT_FLAG_RHF | URT_FLAG_RX | URT_FLAG_FE | URT_FLAG_PE | URT_FLAG_NCE | URT_FLAG_ROVR));
	SET_BIT( URT6->INT.W , (URT_IT_ERR | URT_IT_RX ));
	
	NVIC_EnableIRQ(URT4x_IRQn);
}

/**
* @ UART RS485 Data LCD - NhatTV add
**/
void MX_URT7_Init(void)
{
	// ------------------------------------------------------------------------
	// 1.Initial GPIO
	// TX : PC10 - Push pull mode.
	// RX : PC11 - Open drain with internal pull up R. 
	// ------------------------------------------------------------------------
	GPIO_InitTypeDef PINX_InitStruct;
	PINX_InitStruct.Mode           = GPIO_MODE_OPENDRAIN_O;
	PINX_InitStruct.Pull           = GPIO_PULLUP;
	PINX_InitStruct.Speed          = GPIO_SPEED_HIGH;
	PINX_InitStruct.OUTDrive       = GPIO_OUTDRIVE_LEVEL0;
	PINX_InitStruct.FilterDivider  = GPIO_FILTERDIVIDER_BYPASS;
	PINX_InitStruct.Inverse        = GPIO_INVERSE_DISABLE;
	PINX_InitStruct.Alternate      = 11;
	
	MID_GPIO_Pin_Init(PINC(11), &PINX_InitStruct);
	PINX_InitStruct.Mode           = GPIO_MODE_PUSHPULL_O;
	MID_GPIO_Pin_Init(PINC(10), &PINX_InitStruct);
	
	// ------------------------------------------------------------------------
	// 2.Initial URT
	// ------------------------------------------------------------------------
	mURT7.Instance            =  URT7;
	mURT7.Init.BaudRate       =  9600;                            
	mURT7.Init.WordLength     =  UART_WORDLENGTH_8B;
	mURT7.Init.HWFlowCtrl     =  URT_HWCONTROL_NONE;
	mURT7.Init.Mode           =  URT_TX_RX;
	mURT7.Init.OneBitSampling =  URT_ONEBIT_SAMPLE_THREE;
	mURT7.Init.Parity         =  URT_PARITY_NO;
	mURT7.Init.StopBits       =  URT_STOPBIT_1_0;
	
	MID_URT_Init(&mURT7);
	
	SET_BIT(URT7->CR4.W, URT_CR4_RDAT_CLR_mask_w);
	SET_BIT(URT7->STA.W, (URT_FLAG_RHF | URT_FLAG_RX | URT_FLAG_FE | URT_FLAG_PE | URT_FLAG_NCE | URT_FLAG_ROVR));
	SET_BIT( URT7->INT.W , (URT_IT_ERR | URT_IT_RX ));
	
	NVIC_EnableIRQ(URT4x_IRQn);
}

/*************** IRQ URT HANDLER ***************/
void URT0_IRQHandler(void)
{
	uint32_t MID_URTIRQ_Flag;
	MID_URTIRQ_Flag = (READ_REG( URT0->STA.W)) & (READ_REG( URT0->INT.W));

	if((MID_URTIRQ_Flag & URT_IT_ERR) == 0)
	{
		if((MID_URTIRQ_Flag & URT_IT_RX)!=0)
		{
//			SLAVE_Rx_URT(URT0->RDAT.B[0]);
		}
	}

	//If some error occur.
	if( ( MID_URTIRQ_Flag & URT_IT_ERR)!=0)
	{
		__DRV_URT_CLEAR_FLAG( &mURT0 , 0xffff);
	}
}

void URT123_IRQHandler(void)
{
	uint32_t MID_URTIRQ_Flag;
	MID_URTIRQ_Flag = (READ_REG( URT1->STA.W)) & (READ_REG( URT1->INT.W));

	if((MID_URTIRQ_Flag & URT_IT_ERR) == 0)
	{
		if((MID_URTIRQ_Flag & URT_IT_RX)!=0)
		{
			RS485_Rx_URT(URT1->RDAT.B[0]);
			LCD_RX_URT(URT1->RDAT.B[0]); // NhatTV add
		}
	}

	//If some error occur.
	if( ( MID_URTIRQ_Flag & URT_IT_ERR)!=0)
	{
		__DRV_URT_CLEAR_FLAG( &mURT1 , 0xffff);
	}
	MID_URTIRQ_Flag = (READ_REG( URT2->STA.W)) & (READ_REG( URT2->INT.W));

	if((MID_URTIRQ_Flag & URT_IT_ERR) == 0)
	{
		if((MID_URTIRQ_Flag & URT_IT_RX)!=0)
		{
        RF_Rx_URT(URT2->RDAT.B[0]);
		}
	}

	//If some error occur.
	if( ( MID_URTIRQ_Flag & URT_IT_ERR)!=0)
	{
		__DRV_URT_CLEAR_FLAG( &mURT2 , 0xffff);
	}
	
}

void URT4x_IRQHandler(void)
{
	uint32_t MID_URTIRQ_Flag;
	MID_URTIRQ_Flag = (READ_REG( URT4->STA.W)) & (READ_REG( URT4->INT.W));

	if((MID_URTIRQ_Flag & URT_IT_ERR) == 0)
	{
		if((MID_URTIRQ_Flag & URT_IT_RX)!=0)
		{
//      SLAVE_Rx_URT(URT4->RDAT.B[0]);
		}
	}

	//If some error occur.
	if( ( MID_URTIRQ_Flag & URT_IT_ERR)!=0)
	{
		__DRV_URT_CLEAR_FLAG( &mURT4 , 0xffff);
	}
	
  // URT5
	MID_URTIRQ_Flag = (READ_REG( URT5->STA.W)) & (READ_REG( URT5->INT.W));

	if((MID_URTIRQ_Flag & URT_IT_ERR) == 0)
	{
		if((MID_URTIRQ_Flag & URT_IT_RX)!=0)
		{
				FW_Rx_URT(URT5->RDAT.B[0]);
				
		}
	}

	//If some error occur.
	if( ( MID_URTIRQ_Flag & URT_IT_ERR)!=0)
	{
		__DRV_URT_CLEAR_FLAG( &mURT5 , 0xffff);
	}
	
// NhatTV add URT6 - forward data URT1
	MID_URTIRQ_Flag = (READ_REG( URT6->STA.W)) & (READ_REG( URT6->INT.W));

	if((MID_URTIRQ_Flag & URT_IT_ERR) == 0)
	{
		if((MID_URTIRQ_Flag & URT_IT_RX)!=0)
		{
        RS485_Rx_URT(URT6->RDAT.B[0]);
        LCD_RX_URT(URT6->RDAT.B[0]);
		}
	}
// NhatTV add debug
	MID_URTIRQ_Flag = (READ_REG( URT7->STA.W)) & (READ_REG( URT7->INT.W));

	if((MID_URTIRQ_Flag & URT_IT_ERR) == 0)
	{
		if((MID_URTIRQ_Flag & URT_IT_RX)!=0)
		{
        if (URT7->RDAT.B[0] == 0x69)
        {
            g_bFlagDebug = TRUE;
        }
        else
        {
            g_bFlagDebug = FALSE;
        }
		}
	}

	//If some error occur.
	if( ( MID_URTIRQ_Flag & URT_IT_ERR)!=0)
	{
	__DRV_URT_CLEAR_FLAG( &mURT6 , 0xffff);
	}
}

void sendDataURT1(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut) {

		MID_URT_Transmit(&mURT1, pData, nLength, nTimeOut);
    MID_URT_Transmit(&mURT6, pData, nLength, nTimeOut);
}

void sendDataURT_Core(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut) { // Send data to core
  
    MID_URT_Transmit(&mURT1, pData, nLength, nTimeOut);
}

void sendDataURT6(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut) {

    MID_URT_Transmit(&mURT6, pData, nLength, nTimeOut);
}

void sendDataURT4(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut) {

		MID_URT_Transmit(&mURT4, pData, nLength, nTimeOut);
}

void writeDataDebug(uint8_t * pData, uint32_t nLength, uint32_t nTimeOut) {
    
    if (g_bFlagDebug == TRUE) {
        MID_URT_Transmit(&mURT7, pData, nLength, nTimeOut);
    }
}
