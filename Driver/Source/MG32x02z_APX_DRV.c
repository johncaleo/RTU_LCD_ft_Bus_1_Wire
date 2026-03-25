/**
 ******************************************************************************
 *
 * @file        MG32x02z_APX_DRV.c
 *
 * @brief       This file provides firmware functions to manage the following 
 *              functionalities of the APB peripheral:
 *
 * @par         Project
 *              MG32x02z
 * @version     V1.13
 * @date        2021/02/25
 * @author      Megawin Software Center
 * @copyright   Copyright (c) 2017 MegaWin Technology Co., Ltd.
 *              All rights reserved.
 *
 ******************************************************************************
 * @par 		Disclaimer 
 *		The Demo software is provided "AS IS"  without any warranty, either 
 *		expressed or implied, including, but not limited to, the implied warranties 
 *		of merchantability and fitness for a particular purpose.  The author will 
 *		not be liable for any special, incidental, consequential or indirect 
 *		damages due to loss of data or any other reason. 
 *		These statements agree with the world wide and local dictated laws about 
 *		authorship and violence against these laws. 
 ******************************************************************************
 ******************************************************************************
 */ 


#include "MG32x02z_APX_DRV.h"


/**
 * @name	CCL's truth table control
 *   		
 */ 
///@{  
/**
 *******************************************************************************
 * @brief	    Select CCLx truth table function.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	TFunc: specifies truth table function.
 *  @arg\b      APX_3IN_AND: Run truth table with 3-input "AND".
 *  @arg\b      APX_3IN_NAND: Run truth table with 3-input "AND".
 *  @arg\b      APX_3IN_OR: Run truth table with 3-input "AND".
 *  @arg\b      APX_3IN_NOR: Run truth table with 3-input "AND".
 *  @arg\b      APX_3IN_XOR: Run truth table with 3-input "AND".
 *  @arg\b      APX_3IN_XNOR: Run truth table with 3-input "AND".
 *  @arg\b      APX_2IN_AND: Run truth table with 2-input "OR". *[IN2] mask.
 *  @arg\b      APX_2IN_NAND: Run truth table with 2-input "OR". *[IN2] mask.
 *  @arg\b      APX_2IN_OR: Run truth table with 2-input "OR". *[IN2] mask.
 *  @arg\b      APX_2IN_NOR: Run truth table with 2-input "OR". *[IN2] mask.
 *  @arg\b      APX_2IN_XOR: Run truth table with 2-input "OR". *[IN2] mask.
 *  @arg\b      APX_2IN_XNOR: Run truth table with 2-input "OR". *[IN2] mask.
 *  @arg\b      APX_IN0_NOT: Run truth table with "NOT" IN0.
 *  @arg\b      APX_IN1_NOT: Run truth table with "NOT" IN1.
 *  @arg\b      APX_IN2_NOT: Run truth table with "NOT" IN2.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_CCLTruthTable_Select(CCL1, APX_3IN_NOR);
 * @endcode
 *******************************************************************************
 */
void APX_CCLTruthTable_Select(CCL_Struct* CCLx, APX_TruthTableDef TFunc)
{
    CCLx->CCLx0.MBIT.TRUTH = TFunc;
}

/**
 *******************************************************************************
 * @brief	    Turn on/off Truth table function.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	NewState: new state of truth table.
 *      	    This parameter can be: ENABLE or DISABLE.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_CCLTruthTable_Cmd(CCL0, ENABLE);
 * @endcode
 *******************************************************************************
 */
void APX_CCLTruthTable_Cmd(CCL_Struct* CCLx, FunctionalState NewState)
{
    CCLx->CCLx0.MBIT.TEN = NewState;
}

///@}




/**
 * @name	CCL control
 *   		
 */ 
///@{  

/**
 *******************************************************************************
 * @brief       Get CCLx output state.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @return		return OBMx output 0/1 state 
 *  @arg        DRV_Logic1 : '1' 
 *  @arg        DRV_Logic0 : '0'
 * @note 
 * @par         Example
 * @code
    tmp = APX_GetCCLxOutputState(OBM1);
 * @endcode
 *******************************************************************************
 */
DRV_Return APX_GetCCLxOutputState(CCL_Struct* CCLx)
{
    if (CCLx == CCL0)
    {
        if (APX->STA.MBIT.CCL0_OUT)
            return DRV_Logic1;
        else 
            return DRV_Logic0;
    }
    if (APX->STA.MBIT.CCL1_OUT)
        return DRV_Logic1;
    else 
        return DRV_Logic0;
}

/**
 *******************************************************************************
 * @brief	    Config CCL0 sequential logic input CCL_S0 select.
 * @param[in]   CCLx: where x can be 0 to select the CCLx peripheral.
 * @param[in] 	CCLxSQIN : specifies the CCL_S0 logic to be used
 *  @arg	    APX_CCLx_S0_0 : CCLx_S0 sequential logic input is '0'. 
 *	@arg	    APX_CCLx_S0_1 : CCLx_S0 sequential logic input is '1'. 
 *  @arg	    APX_CCLx_S0_CCL1_S1 : CCL0_S0 sequential logic input is CCL_S1.
 *                                    This item is only for CCL0.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SetCCLSnState(CCL0, APX_CCLx_S0_1);
 * @endcode
 *******************************************************************************
 */
void APX_SetCCLSnState(CCL_Struct* CCLx, APX_CCLx_SQIN CCLxSQIN)
{
	CCLx->CCLx0.MBIT.SQIN = CCLxSQIN;
}

/**
 *******************************************************************************
 * @brief	    Inverse CCLx output.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	NewState: inverse External Trigger
 *      	    This parameter can be: ENABLE or DISABLE.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_InverseCCLOutput_Cmd(CCL0, ENABLE);
 * @endcode
 *******************************************************************************
 */
void APX_InverseCCLOutput_Cmd(CCL_Struct* CCLx, FunctionalState NewState)
{
    CCLx->CCLx0.MBIT.INV = NewState;
    
}

/**
 *******************************************************************************
 * @brief	    Config CCLx input clock divider.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	INTClockSrc : specifies the CCL internal clock divider to be used
 *  @arg	    APX_IntDIV1 : divided by 1.
 *	@arg	    APX_IntDIV2 : divided by 2.
 *  @arg	    APX_IntDIV4 : divided by 4.
 *	@arg	    APX_IntDIV8 : divided by 8.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SetCCLIntClockDivider(CCL0, APX_IntDIV4);
 * @endcode
 *******************************************************************************
 */
void APX_SetCCLIntClockDivider(CCL_Struct* CCLx, APX_INTClockDivDef INTClockSrc)
{
	CCLx->CCLx0.MBIT.DIV = INTClockSrc;
}

/**
 *******************************************************************************
 * @brief	    Config CCLx sequential logic mode.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	INTClockSrc : specifies the Main Counter direction to be used
 *  @arg	    APX_SQSEL_DISABLE=0: CCL sequential logic mode select disable.
 *	@arg	    APX_SQSEL_D_Flipflop: CCL sequential logic mode select D flip flop.
 *  @arg	    APX_SQSEL_JK_Flipflop: CCL sequential logic mode select JK flip flop.
 *	@arg	    APX_SQSEL_D_Latch: CCL sequential logic mode select D latch.
 *	@arg	    APX_SQSEL_RS_Latch: CCL sequential logic mode select RS latch.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SQSEL_Select(CCL0, APX_SQSEL_JK_Flipflop);
 * @endcode
 *******************************************************************************
 */
void APX_SQSEL_Select(CCL_Struct* CCLx, APX_SQLogicModeSel INTClockSrc)
{
	CCLx->CCLx0.MBIT.SQSEL = INTClockSrc;
}

/**
 *******************************************************************************
 * @brief	    Config CCLx edge detect mode.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	EdgeSel : specifies the Main Counter direction to be used
 *  @arg	    APX_CCL_Disable: disable detect function.
 *	@arg	    APX_CCL_RisingEdge: Rising edge detect function.
 *  @arg	    APX_CCL_FallingEdge: Falling edge detect function.
*	@arg	    APX_CCL_DualEdge: dual edge to detect function.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_EDSEL_Select(CCL0, APX_CCL_RisingEdge);
 * @endcode
 *******************************************************************************
 */
void APX_EDSEL_Select(CCL_Struct* CCLx, APX_EdgeDetectSel EdgeSel)
{
	CCLx->CCLx0.MBIT.EDSEL = EdgeSel;
}

/**
 *******************************************************************************
 * @brief	    Config CCLx filter.   
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	FilterDef: specifies filter function
 *  @arg\b      APX_DisableFilter: Disable filter. 
 *  @arg\b      APX_SYNCFilter: Synchronizer enabled. 
 *  @arg\b      APX_FILTER: Filter enabled. 
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SetFilterFunction( CCL0, APX_SYNCFilter);
 * @endcode
 *******************************************************************************
 */
void APX_SetFilterFunction(CCL_Struct* CCLx, APX_CCLFilterDef FilterDef)
{
    CCLx->CCLx0.MBIT.FTSEL = FilterDef;
}

/**
 *******************************************************************************
 * @brief	    Turn on/off CCLx.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	NewState: new state of truth table.
 *      	    This parameter can be: ENABLE or DISABLE.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_CCL_Cmd(CCL0, ENABLE);
 * @endcode
 *******************************************************************************
 */
void APX_CCL_Cmd(CCL_Struct* CCLx, FunctionalState NewState)
{
    CCLx->CCLx0.MBIT.EN = NewState;
}
///@}




/**
 * @name	CCL MUX input select
 *   		
 */ 
///@{  
/**
 *******************************************************************************
 * @brief	    Config CCL MUX2 source.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	MUX2Sel: specifies the timer IC0's source  
 *  @arg\b      APX_MUX2_DISABLE: Disable CCL MUX2. 
 *  @arg\b      APX_MUX2_CCL_SEQ: CCL MUX2 is from CCLx_SEQ. 
 *  @arg\b      APX_MUX2_CCL_AO: CCL MUX2 is from CCLx_AO. 
 *  @arg\b      APX_MUX2_PC1: CCL MUX2 is from PC1. 
 *  @arg\b      APX_MUX2_PA10: CCL MUX2 is from PA10. 
 *  @arg\b      APX_MUX2_PB2: CCL MUX2 is from PB2. 
 *  @arg\b      APX_MUX2_PB10: CCL MUX2 is from PB10. 
 *  @arg\b      APX_MUX2_PE2: CCL MUX2 is from PE2. 
 *  @arg\b      APX_MUX2_ADC0_OUT: CCL MUX2 is from ADC0_OUT. 
 *  @arg\b      APX_MUX2_URT4_TX: CCL MUX2 is from URT4_TX. 
 *  @arg\b      APX_MUX2_SPI0_CLK: CCL MUX2 is from SPI0_CLK. 
 *  @arg\b      APX_MUX2_TM36_OC2: CCL MUX2 is from TM36_OC2. 
 *  @arg\b      APX_MUX2_TM20_OC00: CCL MUX2 is from TM20_OC00. 
 *  @arg\b      APX_MUX2_SDT_P0: CCL MUX2 is from SDT_P0. 
 *  @arg\b      APX_MUX2_OBM_I1: CCL MUX2 is from OBM_I1. 
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_CCLMUX2_Select(CCL1, APX_MUX2_PA10);
 * @endcode
 *******************************************************************************
 */
void APX_CCLMUX2_Select(CCL_Struct* CCLx, APX_CCL_MUX2Def MUX2Sel)
{
    CCLx->CCLx1.MBIT.MUX2 = MUX2Sel;
}

/**
 *******************************************************************************
 * @brief	    Config CCL MUX1 source.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	MUX1Sel: specifies the timer IC0's source  
 *  @arg\b      APX_MUX1_DISABLE: Disable CCL MUX1. 
 *  @arg\b      APX_MUX1_CCL_SEQ: CCL MUX1 is from CCLx_SEQ. 
 *  @arg\b      APX_MUX1_CCL_AO: CCL MUX1 is from CCLx_AO. 
 *  @arg\b      APX_MUX1_PB3: CCL MUX1 is from PB3. 
 *  @arg\b      APX_MUX1_PA9: CCL MUX1 is from PA9. 
 *  @arg\b      APX_MUX1_PB1: CCL MUX1 is from PB1. 
 *  @arg\b      APX_MUX1_PB9: CCL MUX1 is from PB9. 
 *  @arg\b      APX_MUX1_PE1: CCL MUX1 is from PE1. 
 *  @arg\b      APX_MUX1_CMP1_OUT: CCL MUX1 is from CMP1_OUT. 
 *  @arg\b      APX_MUX1_URT1_TX: CCL MUX1 is from URT1_TX. 
 *  @arg\b      APX_MUX1_SPI0_MISO: CCL MUX1 is from SPI0_MISO. 
 *  @arg\b      APX_MUX1_TM36_OC10: CCL MUX1 is from TM36_OC10. 
 *  @arg\b      APX_MUX1_TM26_OC10: CCL MUX1 is from TM26_OC10. 
 *  @arg\b      APX_MUX1_SDT_I1: CCL MUX1 is from SDT_I1. 
 *  @arg\b      APX_MUX1_OBM_I0: CCL MUX1 is from OBM_I0. 
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_CCLMUX1_Select(CCL0, APX_MUX1_PB3);
 * @endcode
 *******************************************************************************
 */
void APX_CCLMUX1_Select(CCL_Struct* CCLx, APX_CCL_MUX1Def MUX1Sel)
{
    CCLx->CCLx1.MBIT.MUX1 = MUX1Sel;
}


/**
 *******************************************************************************
 * @brief	    Config CCL MUX0 source.
 * @param[in]   CCLx: where x can be 0,1 to select the CCLx peripheral.
 * @param[in] 	MUX0Sel: specifies the timer IC0's source  
 *  @arg\b      APX_MUX0_DISABLE: Disable CCL MUX0. 
 *  @arg\b      APX_MUX0_CCL_SEQ: CCL MUX0 is from CCLx_SEQ. 
 *  @arg\b      APX_MUX0_CCL_AO: CCL MUX0 is from CCLx_AO. 
 *  @arg\b      APX_MUX0_PB11: CCL MUX0 is from PB11. 
 *  @arg\b      APX_MUX0_PA8: CCL MUX0 is from PA8. 
 *  @arg\b      APX_MUX0_PB0: CCL MUX0 is from PB0. 
 *  @arg\b      APX_MUX0_PB8: CCL MUX0 is from PB8. 
 *  @arg\b      APX_MUX0_PE0: CCL MUX0 is from PE0. 
 *  @arg\b      APX_MUX0_CMP0_OUT: CCL MUX0 is from CMP1_OUT. 
 *  @arg\b      APX_MUX0_URT0_TX: CCL MUX0 is from URT1_TX. 
 *  @arg\b      APX_MUX0_SPI0_MOSI: CCL MUX0 is from SPI0_MOSI. 
 *  @arg\b      APX_MUX0_TM36_OC00: CCL MUX0 is from TM36_OC00. 
 *  @arg\b      APX_MUX0_TM26_OC00: CCL MUX0 is from TM26_OC00. 
 *  @arg\b      APX_MUX0_SDT_I0: CCL MUX0 is from SDT_I0. 
 *  @arg\b      APX_MUX0_OBM_P0: CCL MUX0 is from OBM_P0. 
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_CCLMUX0_Select(CCL1, APX_MUX0_PB8);
 * @endcode
 *******************************************************************************
 */
void APX_CCLMUX0_Select(CCL_Struct* CCLx, APX_CCL_MUX0Def MUX0Sel)
{
    CCLx->CCLx1.MBIT.MUX0 = MUX0Sel;
}

///@}




/**
 * @name	SDT driver
 *   		
 */ 
///@{  
/**
 *******************************************************************************
 * @brief	    Reload simultaneously to prevent glitch.
 * @param[in] 	PSTAInit: Initial PSTA state
 *  @arg\b      0: Logic 0.
 *  @arg\b      1: Logic 1.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SDTUploadPSTA(TM_StopReload);
 * @endcode
 *******************************************************************************
 */
void APX_SDTUploadPSTA(uint8_t PSTAInit)
{
    if (PSTAInit == 1)
    {
        APX->SDT0.W |= APX_SDT_PSTA_unLock | APX_SDT0_SDT_PSTA_1_w;
    }
    else
    {
        APX->SDT0.W = (APX->SDT0.W & ~APX_SDT0_SDT_PSTA_1_w) | APX_SDT_PSTA_unLock;
    }
        
}

/**
 *******************************************************************************
 * @brief	    Config SDT internal E1SEL output source select.
 * @param[in] 	Event1Src: Initial PSTA state
 *  @arg\b      APX_E1SEL_STR_I0: SDT internal event-1 output source from SDT_I0..
 *  @arg\b      APX_E1SEL_STR_I1: SDT internal event-1 output source from SDT_I1..
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_E1SEL_Select(APX_E1SEL_STR_I1);
 * @endcode
 *******************************************************************************
 */
void APX_E1SEL_Select(APX_SDT_E1SELSrcDef Event1Src)
{
    APX->SDT0.MBIT.SDT_E1SEL = Event1Src;
        
}

/**
 *******************************************************************************
 * @brief	    Config SDT internal event-0 output inactive trigger source.
 * @param[in] 	InactiveSel : specifies the event-0 output inactive trigger source
 *  @arg	    APX_E0NS_PROC0 : idle state detect event.
 *  @arg	    APX_E0NS_PROC1: state procedure-1 detect event.
 *  @arg	    APX_E0NS_PROC2: state procedure-2 detect event.
 *  @arg	    APX_E0NS_PROC3: state procedure-3 detect event.
 *  @arg	    APX_E0NS_PROC4: state procedure-4 detect event.
 *  @arg	    APX_E0NS_PROC5: state procedure-5 detect event.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_E0NS_Select(APX_E0NS_PROC1);
 * @endcode
 *******************************************************************************
 */
void APX_E0NS_Select(APX_E0NSDef InactiveSel)
{
    APX->SDT0.MBIT.SDT_E0NS = InactiveSel;
}

/**
 *******************************************************************************
 * @brief	    Config SDT internal event-0 output active trigger source.
 * @param[in] 	ActiveSel : specifies the event-0 output active trigger source
 *  @arg	    APX_E0AS_DISABLE : idle state detect event.
 *  @arg	    APX_E0AS_PROC1: state procedure-1 detect event.
 *  @arg	    APX_E0AS_PROC2: state procedure-2 detect event.
 *  @arg	    APX_E0AS_PROC3: state procedure-3 detect event.
 *  @arg	    APX_E0AS_PROC4: state procedure-4 detect event.
 *  @arg	    APX_E0AS_PROC5: state procedure-5 detect event.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_E0AS_Select(APX_E0AS_PROC4);
 * @endcode
 *******************************************************************************
 */
void APX_E0AS_Select(APX_E0ASDef ActiveSel)
{
    APX->SDT0.MBIT.SDT_E0AS = ActiveSel;
}

/**
 *******************************************************************************
 * @brief	    Config SDT output pin SDT_P0 source select.
 * @param[in] 	OutputSrcDef : specifies the event-0 output active trigger source
 *  @arg	    APX_P0_PROC0: state procedure-0 detect event.
 *  @arg	    APX_P0_PROC1: state procedure-1 detect event.
 *  @arg	    APX_P0_PROC2: state procedure-1 detect event.
 *  @arg	    APX_P0_PROC3: state procedure-1 detect event.
 *  @arg	    APX_P0_PROC4: state procedure-1 detect event.
 *  @arg	    APX_P0_PROC5: state procedure-1 detect event.
 *  @arg	    APX_P0_E0: state procedure-1 detect event.
 *  @arg	    APX_P0_E1: state procedure-1 detect event.
 *  @arg	    APX_P0_E2: state procedure-1 detect event.
 *  @arg	    
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SDTOutputSource_Select(APX_P0_PROC2);
 * @endcode
 *******************************************************************************
 */
void APX_SDTOutputSource_Select(APX_P0SrcDef OutputSrcDef)
{
    APX->SDT0.MBIT.SDT_PSEL = OutputSrcDef;
}

/**
 *******************************************************************************
 * @brief	    Config SDT_P0 output mode select.
 * @param[in] 	PMDSSel : specifies the SDT_P0 output mode to be used
 *  @arg	    APX_SDT_NormalOutput : Normal : signal directly output.
 *	@arg	    APX_SDT_ToggleOutput : Toggle : output toggle by detect event.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SDTOutputMode_Select(APX_SDT_ToggleOutput);
 * @endcode
 *******************************************************************************
 */
void APX_SDTOutputMode_Select(APX_SDT_OuptuModeDef PMDSSel)
{
	APX->SDT0.MBIT.SDT_PMDS = PMDSSel;
}


/**
 *******************************************************************************
 * @brief	    Config SDT input clock divider.
 * @param[in] 	INTClockSrc : specifies the SDT internal clock divider to be used
 *  @arg	    APX_IntDIV1 : divided by 1.
 *	@arg	    APX_IntDIV2 : divided by 2.
 *  @arg	    APX_IntDIV4 : divided by 4.
 *	@arg	    APX_IntDIV8 : divided by 8.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SetSDTIntClockDivider(APX_IntDIV4);
 * @endcode
 *******************************************************************************
 */
void APX_SetSDTIntClockDivider(APX_INTClockDivDef INTClockSrc)
{
	APX->SDT0.MBIT.SDT_DIV = INTClockSrc;
}

/**
 *******************************************************************************
 * @brief	    Turn on/off SDT.
 * @param[in] 	NewState: new state of truth table.
 *      	    This parameter can be: ENABLE or DISABLE.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_SDT_Cmd(ENABLE);
 * @endcode
 *******************************************************************************
 */
void APX_SDT_Cmd(FunctionalState NewState)
{
    APX->SDT0.MBIT.SDT_EN = NewState;
}


///@}




/**
 * @name	PROC4 & PROC5 control
 *   		
 */ 
///@{  
/**
 *******************************************************************************
 * @brief	    Set SDT state procedure-4 detect end state index
 * @param[in] 	INTLevel : specifies the PROC4 end state index
 *              The return value 0 to 4 are indicated state index-1 to 5.
 * @return 	    None.
 * @note 
 * @par         Example
 * @code
    temp = APX_GetEndOfPROC4();
 * @endcode
 *******************************************************************************
 */
void APX_SetEndOfPROC4(uint8_t INTLevel)
{
    APX->SDT1.MBIT.SDT_P4E = INTLevel;
}

/**
 *******************************************************************************
 * @brief	    Set SDT state procedure-5 detect end state index
 * @param[in] 	INTLevel : specifies the PROC5 end state index
 *              The return value 0 to 4 are indicated state index-1 to 5.
 * @return 	    None.
 * @note 
 * @par         Example
 * @code
    temp = APX_GetEndOfPROC5();
 * @endcode
 *******************************************************************************
 */
void APX_SetEndOfPROC5(uint8_t INTLevel)
{
    APX->SDT1.MBIT.SDT_P5E = INTLevel;
}

/**
 *******************************************************************************
 * @brief	    Initial SDT state procedure-4 detect input line state setting value.
 * @param[in] 	PROC4LineState: procedure-4 detect input line state setting value.
 *              [0,1] : state-1 value of input line-0,1.
 *              [2,3] : state-2 value of input line-0,1.
 *              [4,5] : state-3 value of input line-0,1.
 *              [6,7] : state-4 value of input line-0,1.
 *              [8,9] : state-5 value of input line-0,1.    
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_PROC4LineState_Init(0x255);
 * @endcode
 *******************************************************************************
 */
void APX_PROC4LineState_Init(uint16_t PROC4LineState)
{
    APX->SDT1.MBIT.SDT_P4S = PROC4LineState;
}

/**
 *******************************************************************************
 * @brief	    Initial SDT state procedure-5 detect input line state setting value.
 * @param[in] 	PROC5LineState: procedure-4 detect input line state setting value.
 *              [0,1] : state-1 value of input line-0,1.
 *              [2,3] : state-2 value of input line-0,1.
 *              [4,5] : state-3 value of input line-0,1.
 *              [6,7] : state-4 value of input line-0,1.
 *              [8,9] : state-5 value of input line-0,1.    
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_PROC5LineState_Init(0x169);
 * @endcode
 *******************************************************************************
 */
void APX_PROC5LineState_Init(uint16_t PROC5LineState)
{
    APX->SDT1.MBIT.SDT_P5S = PROC5LineState;
}

///@}



/**
 * @name	interrupt and flag (SET/CLEAR/Config) 
 *   		
 */ 
///@{ 
/**
 *******************************************************************************
 * @brief	    Config interrupt source (Enable/Disable).
 * @param[in] 	APXx: specifies the APX macro. 
 * @param[in] 	ITsrc: Enable/Disable interrupt source 
 *  @arg\b	    APX_CCL1_IE: CCL-1 output low-to-high detect interrupt enable.
 *  @arg\b	    APX_CCL0_IE: CCL-0 output low-to-high detect interrupt enable.
 *  @arg\b	    APX_SDT_IE5: SDT state procedure-5 detect interrupt enable.
 *  @arg\b	    APX_SDT_IE4: SDT state procedure-4 detect interrupt enable.
 *  @arg\b	    APX_SDT_IE3: SDT state procedure-3 detect interrupt enable.
 *  @arg\b	    APX_SDT_IE2: SDT state procedure-2 detect interrupt enable.
 *  @arg\b	    APX_SDT_IE1: SDT state procedure-1 detect interrupt enable.
 *  @arg\b	    APX_SDT_IE0: SDT state procedure-0 detect interrupt enable.
 * @param[in] 	NewState: new state of the APXx interrupt key.
 *      	    This parameter can be: ENABLE or DISABLE.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_IT_Config(APX, APX_CCL0_IE, ENABLE);
 * @endcode
 *******************************************************************************
 */
void APX_IT_Config(APX_Struct* APXx, uint32_t ITsrc, FunctionalState NewState)
{
    if (NewState == ENABLE)
        APXx->INT.W |= ITsrc;
    else
        APXx->INT.W &= ~ITsrc;
}

/**
 *******************************************************************************
 * @brief	    Enable/Disable all interrupt. 
 * @param[in] 	APXx: specifies the APX macro. 
 * @param[in] 	NewState: new state of the APXx all interrupt key.
 *      	    This parameter can be: ENABLE or DISABLE.
 * @return 	    none.
 * @note 
 * @par         Example
 * @code
    APX_ITEA_Cmd(APX, ENABLE);
 * @endcode
 *******************************************************************************
 */
void APX_ITEA_Cmd(APX_Struct* APXx, FunctionalState NewState)
{
    APXx->INT.MBIT.IEA = NewState;
}

/**
 *******************************************************************************
 * @brief	    Get one interrupt source state.
 * @param[in] 	APXx: specifies the APX macro.
 * @param[in] 	ITSrc: interrupt source item
 *  @arg\b	    APX_CCL1F: CCL-1 output low-to-high detect flag.
 *  @arg\b	    APX_CCL0F: CCL-0 output low-to-high detect flag.
 *  @arg\b	    APX_SDTF5: SDT state procedures-5 detect flag.
 *  @arg\b	    APX_SDTF4: SDT state procedures-4 detect flag.
 *  @arg\b	    APX_SDTF3: SDT state procedures-3 detect flag.
 *  @arg\b	    APX_SDTF2: SDT state procedures-2 detect flag.
 *  @arg\b	    APX_SDTF1: SDT state procedures-1 detect flag.
 *  @arg\b	    APX_SDTF0: SDT state procedures-0 detect flag.
 * @return 	    reference define of DRV_Return.
 *  @arg        DRV_Happened : Happen. 
 *  @arg        DRV_UnHappened : Unhappen.
 * @note 
 * @par         Example
 * @code
    if(APX_GetSingleFlagStatus(APX, APX_CCL0F) == DRV_Happened)
    {
        // to do ...
    }   
 * @endcode
 *******************************************************************************
 */
DRV_Return APX_GetSingleFlagStatus(APX_Struct* APXx, uint32_t ITSrc)
{
    if (APXx->STA.W & ITSrc)
        return DRV_Happened;
    else 
        return DRV_UnHappened;
    
}

/**
 *******************************************************************************
 * @brief	    Get all interrupt source state.
 * @param[in] 	APXx: specifies the APX macro.
 * @return 	    response what happended of STA.
 * @note 
 * @par         Example
 * @code
    tmp = APX_GetAllFlagStatus(APX);
 * @endcode
 *******************************************************************************
 */
uint32_t APX_GetAllFlagStatus(APX_Struct* APXx)
{
    return APXx->STA.W;
}

/**
 *******************************************************************************
 * @brief	    Clear one or all interrupt source state.
 * @param[in] 	APXx: specifies the APX macro.
 * @param[in] 	APX_ITSrc: interrupt source item
 *  @arg\b	    APX_CCL1F: CCL-1 output low-to-high detect flag.
 *  @arg\b	    APX_CCL0F: CCL-0 output low-to-high detect flag.
 *  @arg\b	    APX_SDTF5: SDT state procedures-5 detect flag.
 *  @arg\b	    APX_SDTF4: SDT state procedures-4 detect flag.
 *  @arg\b	    APX_SDTF3: SDT state procedures-3 detect flag.
 *  @arg\b	    APX_SDTF2: SDT state procedures-2 detect flag.
 *  @arg\b	    APX_SDTF1: SDT state procedures-1 detect flag.
 *  @arg\b	    APX_SDTF0: SDT state procedures-0 detect flag.
 * @return 	    none
 * @note 
 * @par         Example
 * @code
    APX_ClearFlag(APX, APX_OBM1F);
 * @endcode
 *******************************************************************************
 */
void APX_ClearFlag(APX_Struct* APXx, uint32_t APX_ITSrc)
{
    APXx->STA.W = APX_ITSrc;
}


///@}
