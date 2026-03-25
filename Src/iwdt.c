#include "iwdt.h"

#include "MG32x02z_SYS_MID.h"
#include "MG32x02z_MEM_MID.h"

IWDT_HandleTypeDef mIWDT;

void MX_IWDT_Init(void)
{
	__DRV_CSC_IWDT_CLK_ENABLE(); 			// from ILRCO=32000kHz
	__DRV_SYS_ENABLE_IT(SYS_IT_IEA);  // enable IT system (have IWDT 
	
	mIWDT.Instance = IWDT;					//Mapping IWDT base address
	mIWDT.Init.Interrupt = IWDT_IT_TIE;                 //ENABLE IWDT
	mIWDT.Init.Prescaler = 6;       //IWDT_PRESCALER_64 ??? -> lib wrong??? 
	if(MID_IWDT_Init(&mIWDT) != MID_OK)
	{
		IWDT_Error_Handler(&mIWDT);
	}
}

void IWDT_Callback(void)
{
  __DRV_IWDT_CLEAR_FLAG(&mIWDT,IWDT_STA_TIEF);
  MID_MEM_WarmResettoAP();
}

void IWDT_reload_counter(void)
{
	MID_IWDT_Refresh(&mIWDT);
}
