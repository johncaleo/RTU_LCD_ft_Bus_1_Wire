#include "adc.h"
#include "math.h"
#include "stdio.h"
#include "urt.h"
#include "control_uart_rs485.h"
#include "modbus_rtu.h"

ADC_HandleTypeDef   mADC;
DMA_HandleTypeDef  	mDMA_ADC;

//uint32_t	adc_raw_reg[SUM_ADC_CH];

void MX_ADC0_Init(void)
{
//	/******* SUM 8 CHANNEL *******/
//	// ADC1:  PA1  - NTC
//	// ADC2:  PA2  - V_OFFSET
//	// ADC3:  PA3  - V_IN
//	// ADC8:  PA8  - POINT_1
//	// ADC9:  PA9  - POINT_2
//	// ADC10: PA10 - POINT_3
//	// ADC11: PA11 - POINT_4
//	// ADC12: PA12 - V_EXT
//	
//	// enable clock
//	__DRV_CSC_ADC0_CLK_ENABLE();
//	
//	ADC_ChannelConfTypeDef      ADCCh;
//	
//	// ------------------------------------------------------------------------
//	// 1.Config ADC base parameter.  
//	// ------------------------------------------------------------------------
//	mADC.Instance                   = ADC0;                     // for ADC0
//	mADC.Init.ADCConType            = ADC_CONV_SINGLE;          // Single-end type
//	mADC.Init.ADCClock              = ADC_CLOCKPROC_DIV16;      // ADC_Clock = ADC_PROC/16 (~50K in 24MHz)
//	mADC.Init.Resolution            = ADC_RESOLUTION_12B;       // ADC conversion resolution
//	mADC.Init.DataAlign             = ADC_DATAALIGN_RIGHT;      // ADC data is Right-justified
//	mADC.Init.ConversionMode        = ADC_SCAN_AUTO;            // Scan continue control to converion 
//	mADC.Init.LowPowerAutoWait      = ADC_WAIT_READ_DATA;        // ADC will replace the older conversion data (WAIT_EN for scan/loop mode)
//	mADC.Init.TriggerConverionSrc   = ADC_SOFTWARE_START;       // ADC trigger event from software command
//	mADC.Init.TriggerConverionEdge  = ADC_TRIGCONVEDGE_NONE;    // ADC convert signal from external trigger event edge select
//	mADC.Init.Overrun               = ADC_ACCEPT_OVERRUN;       // It will overrun the conversion data   
//	mADC.Init.ExtendSamplingTime    = 64;                        // Extend time of 'Sample & Hold' of ADC conversion state (0 ADC_Clock)
//	mADC.Init.PGACmd                = PGA_DISABLE;              // Disable ADC PGA
//	mADC.Init.PGAGain               = 0;                        // PGA Gain=x1, ADC Gain is equal : (1+(ADC0_GAIN_PGA*3)/(63+(63-ADC0_GAIN_PGA)*3))
//	mADC.Instance->START.MBIT.CH_SEL = 0;												// Select Channel: EXTERNAL:0 - INTERNAL:1
//	
//	MID_ADC_Init(&mADC);
//	
//	// ------------------------------------------------------------------------
//	// 2.Enable ADC scan channels.
//	// ------------------------------------------------------------------------
//	ADCCh.Channel                   = ADC_CHANNEL_0;            // select conversion channel mux for ADC_ONESHOT or ADC_REPITIVE_CHANNEL conversion mode   
//	//ADCCh.SequenceChannelMUX				= ADC_ScanCHANNEL_0 | ADC_ScanCHANNEL_1 | ADC_ScanCHANNEL_2 | ADC_ScanCHANNEL_3 | ADC_ScanCHANNEL_4;
//	ADCCh.SequenceChannelMUX = 0xFFFF;
//	MID_ADC_ConfigChannel(&mADC, &ADCCh);
//	
//	// ------------------------------------------------------------------------
//	// 3.Initial DMA. (P2M)
//	// ------------------------------------------------------------------------
//	mDMA_ADC.Instance		            = DMA;
//	mDMA_ADC.DMAChannelIndex        = DMAChannel0;              // only DMA channel0 can support M2M mode  
//	mDMA_ADC.Init.SrcPeri	          = MID_DMA_ADC0_SAMPLE;      // Source symbol is ADC
//	mDMA_ADC.Init.DesPeri	          = MID_DMA_MEMORY_WRITE;     // Destination symbol is Memory
//	mDMA_ADC.Init.BSize 	          = DMA_BSIZE_4BYTE;          // Burst size is 4 byte
//	mDMA_ADC.Init.MEMMode	          = MID_DMA_MEMORY_NORMAL;    // Normal memory access mode    
//	mDMA_ADC.Init.LoopMode	        = DMA_LOOP_ENABLE;         // DISABLE Loop mode
//	mDMA_ADC.Parent                 = &mADC;
//	
//	MID_DMA_Init(&mDMA_ADC);
//	
//	// ------------------------------------------------------------------------
//	// 6.Trigger ADC convert. (for ADC_SCAN_AUTO mode)
//	// ------------------------------------------------------------------------
//	mADC.DMA_Handle                 = &mDMA_ADC;
//	MID_ADC_Start_DMA(&mADC, (uint32_t *)&adc_raw_reg[0], 4 * SUM_ADC_CH);
}

int16_t temp_sensor_calc(int32_t adc_val,float pipe_r_t0)
{
    float temp;
    float rss = 0;

    temp = (float)(adc_val);
    if(temp < MIN_ADC_VALUE)
		{
			return 0;
		}
		else			
		{
			rss = ((4096-temp) * (float)(PIPE_R_Const))/ temp;

			temp = ((PIPE_Beta_Const * PIPE_T0) / ((PIPE_T0 * (log10((rss / pipe_r_t0)) / LOG10_E)) + PIPE_Beta_Const)) - 273.15;

			return (int16_t)(temp*10);
		}
}

/*FORMAT NTC DATA - 2 address
	- NTC temp
	- status
*/

void get_NTC_value(void)
{
	uint8_t id = 0;
	uint16_t address = 0;
	int16_t ntc_data = 0;

	for(id = 0; id < SUM_ADC_CH; id++)
	{
		address = id*DATA_NTC_FORMAT;
		//ntc_data = temp_sensor_calc((adc_raw_reg[id] & 0xffff));
		if((ntc_data < MAX_NTC_TEMP)&&(ntc_data > MIN_NTC_TEMP))
		{
			ntc_buff_data[address++] = ntc_data;
			ntc_buff_data[address++] = 1;
		}
		else
		{
			ntc_buff_data[address++] = 0;
			ntc_buff_data[address++] = 0;
		}
	}
}
void MX_ADC_Deinit(void)
{
	MID_ADC_DeInit(&mADC);
	MID_ADC_Stop_DMA(&mADC);
	MID_DMA_DeInit(&mDMA_ADC);
}

