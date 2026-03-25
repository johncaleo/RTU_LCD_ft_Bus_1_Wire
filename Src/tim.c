#include "tim.h"
#include "gpio.h"
#include "lcd_gpio.h"
#include "bus.h"

TM_HandleTypeDef        mTM01,mTM16, mTM20;

extern uint8_t  timeout_rx_urt;
extern uint8_t  timeout_rx_urt_485;
extern uint8_t  timeout_rx_urt_rf;
extern uint8_t  timeout_rx_urt_fi;
extern uint8_t  timeout_rx_urt_fw;

void MX_TIM01_Init(void)
{
    TM_ClockConfigTypeDef   CKConfig;

    __DRV_CSC_TM01_CLK_ENABLE();

    // ------------------------------------------------------------------------
    // 1.Initial TM01. - Period and Prescaler only 8bit - 4000 Hz
    // ------------------------------------------------------------------------
    mTM01.Instance                  = TM01;
    mTM01.Init.TM_CounterMode       = TM_CASCADE_UP;
    mTM01.Init.TM_Period            = 30 - 1;
    mTM01.Init.TM_Prescaler         = 50 - 1;
    MID_TM_Base_Init(&mTM01);

    // ------------------------------------------------------------------------
    // 2.Initial clock.
    // ------------------------------------------------------------------------
    CKConfig.TM_ClockSource         = TM_INTERNAL_CLOCK;
    CKConfig.TM_ExternalClockSource = 0;
    CKConfig.TM_INTClockDivision    = TM_INTERNALCLOCK_DIVDER_DIV8;
    CKConfig.TM_InternalClockSource = TM_INTERNALCLOCK_PROC;
    MID_TM_ConfigClockSource(&mTM01, &CKConfig);

    // ------------------------------------------------------------------------
    // 3.Enable TM01 and IT.
    // ------------------------------------------------------------------------
    NVIC_EnableIRQ(TM0x_IRQn);
    MID_TM_Base_Stop_IT(&mTM01);
}

void TM0x_IRQHandler(void)
{ 
    MID_TM_IRQHandler(&mTM01);
    HandleTickTM01(); // Tick bus 1 wire 4000 Hz
}

void ResetTM01Counter(void)
{
    TM01->CNT.W = 0;
}

void StartTM01Interrupt(void) {
  
    MID_TM_Base_Start_IT(&mTM01);
}

void StopTM01Interrupt(void) {
  
    MID_TM_Base_Stop_IT(&mTM01);
}
/************************** TIM16 - Tick 1ms **************************/
void MX_TIM16_Init(void) // tick 1ms
{
	__DRV_CSC_TM16_CLK_ENABLE();

	TM_ClockConfigTypeDef   CKConfig;

	// ------------------------------------------------------------------------
	// 1.Initial TM16 for 32-bit of IC.
	// ------------------------------------------------------------------------
	mTM16.Instance                  = TM16;
	mTM16.Init.TM_CounterMode       = TM_CASCADE_UP;
	mTM16.Init.TM_Period            = 125; // 1ms
	mTM16.Init.TM_Prescaler         = 47;
	MID_TM_Base_Init(&mTM16);

	// ------------------------------------------------------------------------
	// 2.Clock initial.
	// ------------------------------------------------------------------------
	CKConfig.TM_ClockSource         = TM_INTERNAL_CLOCK;
	CKConfig.TM_ExternalClockSource = 0;
	CKConfig.TM_INTClockDivision    = TM_INTERNALCLOCK_DIVDER_DIV8; // for 1ms
	CKConfig.TM_InternalClockSource = TM_INTERNALCLOCK_PROC;
	MID_TM_ConfigClockSource(&mTM16, &CKConfig);

	// ------------------------------------------------------------------------
	// 3.Enable TM16 and IT.
	// ------------------------------------------------------------------------
	NVIC_EnableIRQ(TM1x_IRQn);
	MID_TM_Base_Start_IT(&mTM16);
	TM16->INT.MBIT.TIE = 1;     //Timer overflow/underflow interrupt enable
	TM16->INT.MBIT.IEA = 1;     //Timer interrupt all enable
}

void TM1x_IRQHandler(void) // TIMER 16
{
  timeout_rx_urt++;
	timeout_rx_urt_485++;
	timeout_rx_urt_rf++;
	timeout_rx_urt_fi++;
	timeout_rx_urt_fw++;
	MID_TM_IRQHandler(&mTM16);
}

/************************************* TM20 - PWM *******************************************/

void initPWMTM20(void) {

    // ------------------------------------------------------------------------
    // 1.Initial TM20 for 10-bit PWM.
    // ------------------------------------------------------------------------
    TM_OC_InitTypeDef       sConfig;    
    TM_ClockConfigTypeDef   CKConfig;
    mTM20.Instance                  = TM20;
    mTM20.Init.TM_CounterMode       = TM_SEPARATE_UP;
    mTM20.Init.TM_Period            = DUTY_CYCLE_PWM - 1;
    mTM20.Init.TM_Prescaler         = 0;
    MID_TM_PWM_Init(&mTM20);
    
    // ------------------------------------------------------------------------
    // 2.Initial TM20 clock mode.
    // ------------------------------------------------------------------------
    CKConfig.TM_ClockSource         = TM_INTERNAL_CLOCK;
    CKConfig.TM_ExternalClockSource = 0;
    CKConfig.TM_INTClockDivision    = TM_INTERNALCLOCK_DIVDER_DIV8;
    CKConfig.TM_InternalClockSource = TM_INTERNALCLOCK_PROC;
    
    MID_TM_ConfigClockSource(&mTM20, &CKConfig);  
    
    // ------------------------------------------------------------------------
    // 3.TM20 PWM output channel configuration.
    // ------------------------------------------------------------------------
    MID_TM_OC_Struct_Init(&sConfig);
    sConfig.OCMode = TM_CH_16bit_PWM;
    sConfig.Pulse = 0;
    MID_TM_PWM_ConfigChannel(&mTM20, &sConfig, MID_TM_Channel1);
    MID_TM_PWM_Stop(&mTM20, MID_TM_Channel1);
}


void startPWMTM20(void * pData) {
  
    MID_TM_PWM_Start(&mTM20, MID_TM_Channel1);
}

void stopPWMTM20(void * pData) {
  
    MID_TM_PWM_Stop(&mTM20, MID_TM_Channel1);
}

void updatePWMTM20(uint8_t nPercent) {
    
    uint16_t nValue = nPercent * SCALE_PERCENT_PWM;
    if(nPercent >= 100) {
        nValue = DUTY_CYCLE_PWM - 1;
    }
    __DRV_TM_SET_COMPARE_B(&mTM20, MID_TM_Channel1, nValue);
}
