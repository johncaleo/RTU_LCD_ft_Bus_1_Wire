/**
 ******************************************************************************
 *
 * @file        MG32x02z_APX_DRV.H
 *
 * @brief       This file contains all the functions prototypes for the APX
 *              firmware library.
 *
 * @par         Project
 *              MG32x02z
 * @version     V1.01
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
#ifndef __MG32x02z_APX_DRV_H
#define __MG32x02z_APX_DRV_H
//#define _MG32x02z_APX_DRV_H_VER 0.01

#ifdef __cplusplus
extern "C" {
#endif

#include "MG32x02z__Common_DRV.H"
#include "MG32x02z_APX.H"
#include "MG32x02z__ExtraStruct.h"



/**
 * @brief  	simple define
 *
 */ 
#define APX_SDT_PSTA_unLock     APX_SDT0_SDT_LCK_un_locked_w    /*!< APX_SDT_PSTA register write access protected control. */    


/**
 * @name	APX_ITSTAFlag
 *   	    APX status flag 
 */ 
//!@{
#define APX_CCL1F       APX_STA_CCL1F_happened_w        /*!< CCL-1 output low-to-high detect flag. */
#define APX_CCL0F       APX_STA_CCL0F_happened_w        /*!< CCL-0 output low-to-high detect flag. */
#define APX_SDTF5       APX_STA_SDTF5_happened_w        /*!< SDT state procedures-5 detect flag. */
#define APX_SDTF4       APX_STA_SDTF4_happened_w        /*!< SDT state procedures-4 detect flag. */
#define APX_SDTF3       APX_STA_SDTF3_happened_w        /*!< SDT state procedures-3 detect flag. */
#define APX_SDTF2       APX_STA_SDTF2_happened_w        /*!< SDT state procedures-2 detect flag. */
#define APX_SDTF1       APX_STA_SDTF1_happened_w        /*!< SDT state procedures-1 detect flag. */
#define APX_SDTF0       APX_STA_SDTF0_happened_w        /*!< SDT state procedures-0 detect flag. */
//!@}

/**
 * @name	APX_InterruptBitDef
 *   	    APX interrupt bir definition
 */ 
//!@{
#define APX_CCL1_IE     APX_INT_CCL1_IE_enable_w        /*!< CCL-1 output low-to-high detect interrupt enable. */
#define APX_CCL0_IE     APX_INT_CCL0_IE_enable_w        /*!< CCL-0 output low-to-high detect interrupt enable. */
#define APX_SDT_IE5     APX_INT_SDT_IE5_enable_w        /*!< SDT state procedure-5 detect interrupt enable. */
#define APX_SDT_IE4     APX_INT_SDT_IE4_enable_w        /*!< SDT state procedure-4 detect interrupt enable. */
#define APX_SDT_IE3     APX_INT_SDT_IE3_enable_w        /*!< SDT state procedure-3 detect interrupt enable. */
#define APX_SDT_IE2     APX_INT_SDT_IE2_enable_w        /*!< SDT state procedure-2 detect interrupt enable. */
#define APX_SDT_IE1     APX_INT_SDT_IE1_enable_w        /*!< SDT state procedure-1 detect interrupt enable. */
#define APX_SDT_IE0     APX_INT_SDT_IE0_enable_w        /*!< SDT state procedure-0 detect interrupt enable. */
#define APX_SDT_IEA     APX_INT_IEA_enable_w            /*!< APX interrupt all enable. */
//!@}


/** 
 * @enum		APX_CCLx_SQIN
 * @brief		APX CCLx_SQIN definition
 */        
typedef enum 
{
    APX_CCLx_S0_0 = 0,                      /*!< CCLx_S0 sequential logic input is '0'. */
    APX_CCLx_S0_1,                          /*!< CCLx_S0 sequential logic input is '1'. */
    APX_CCLx_S0_CCL1_S1,                    /*!< CCLx_S0 sequential logic input is CCL_S1. (Only for CCL0) */
} APX_CCLx_SQIN;


/** 
 * @enum		APX_TruthTableDef
 * @brief		APX Truth table definition
 */        
typedef enum 
{
    APX_3IN_AND     = 0x80,                 /*!< Run truth table with 3-input "AND". */
    APX_3IN_NAND    = 0x7F,                 /*!< Run truth table with 3-input "NAND". */
    APX_3IN_OR      = 0xFE,                 /*!< Run truth table with 3-input "OR". */
    APX_3IN_NOR     = 0x01,                 /*!< Run truth table with 3-input "NOR". */
    APX_3IN_XOR     = 0x96,                 /*!< Run truth table with 3-input "XOR". */
    APX_3IN_XNOR    = 0x69,                 /*!< Run truth table with 3-input "XNOR". */
    APX_2IN_AND     = 0x08,                 /*!< Run truth table with 2-input "AND". *[IN2] mask. */
    APX_2IN_NAND    = 0x07,                 /*!< Run truth table with 2-input "NAND". *[IN2] mask. */
    APX_2IN_OR      = 0x0E,                 /*!< Run truth table with 2-input "OR". *[IN2] mask. */
    APX_2IN_NOR     = 0x01,                 /*!< Run truth table with 2-input "NOR". *[IN2] mask. */
    APX_2IN_XOR     = 0x06,                 /*!< Run truth table with 2-input "XOR". *[IN2] mask. */
    APX_2IN_XNOR    = 0x09,                 /*!< Run truth table with 2-input "XNOR". *[IN2] mask. */
    APX_IN0_NOT     = 0x55,                 /*!< Run truth table with "NOT" IN0. */
    APX_IN1_NOT     = 0x33,                 /*!< Run truth table with "NOT" IN1. */
    APX_IN2_NOT     = 0x0F,                 /*!< Run truth table with "NOT" IN2. */
} APX_TruthTableDef;

/** 
 * @enum		APX_INTClockDivDef
 * @brief		APX internal clock divider definition
 */        
typedef enum 
{ 
    APX_IntDIV1=0,                          /*!< APX internal clock divider (DIV1). */
    APX_IntDIV2,                            /*!< APX internal clock divider (DIV2). */
    APX_IntDIV4,                            /*!< APX internal clock divider (DIV4). */
    APX_IntDIV8                             /*!< APX internal clock divider (DIV8). */
} APX_INTClockDivDef;

/** 
 * @enum		APX_SQLogicModeSel
 * @brief		CCL sequential logic mode select.
 */        
typedef enum 
{ 
    APX_SQSEL_DISABLE=0,                    /*!< CCL sequential logic mode select disable. */
    APX_SQSEL_D_Flipflop,                   /*!< CCL sequential logic mode select D flip flop. */
    APX_SQSEL_JK_Flipflop,                  /*!< CCL sequential logic mode select JK flip flop. */
    APX_SQSEL_D_Latch,                      /*!< CCL sequential logic mode select D latch. */
    APX_SQSEL_RS_Latch,                     /*!< CCL sequential logic mode select RS latch. */
} APX_SQLogicModeSel;


/** 
 * @enum		APX_EdgeDetectSel
 * @brief		CCL edge detector mode select.
 */    
typedef enum 
{
    APX_CCL_Disable=0,                      /*!< disable detect function */
    APX_CCL_RisingEdge,                     /*!< Rising edge detect function */
    APX_CCL_FallingEdge,                    /*!< Falling edge detect function */
    APX_CCL_DualEdge                        /*!< dual edge to detect function */
} APX_EdgeDetectSel;


/** 
 * @enum		APX_CCLFilterDef
 * @brief		CCL filter function
 */        
typedef enum
{
    APX_DisableFilter=0,                    /*!< Disable filter. */
    APX_SYNCFilter,                         /*!< Synchronizer enabled. */
    APX_FILTER,                             /*!< Filter enabled. */
} APX_CCLFilterDef;

#if defined(MG32_3RD)
/** 
 * @enum		APX_CCL_MUX2Def
 * @brief		CCL IN2 input Mux select
 */        
typedef enum 
{
    APX_MUX2_DISABLE = 0,                   /*!< Disable CCL MUX2. */
    APX_MUX2_CCL_SEQ,                       /*!< CCL MUX2 is from CCLx_SEQ. */
    APX_MUX2_CCL_AO,                        /*!< CCL MUX2 is from CCLx_AO. */
    APX_MUX2_PC1,                           /*!< CCL MUX2 is from PC1. */
    APX_MUX2_PA10,                          /*!< CCL MUX2 is from PA10. */
    APX_MUX2_PB2,                           /*!< CCL MUX2 is from PB2. */
    APX_MUX2_PB10,                          /*!< CCL MUX2 is from PB10. */
    APX_MUX2_PE2,                           /*!< CCL MUX2 is from PE2. */
    APX_MUX2_ADC0_OUT,                      /*!< CCL MUX2 is from ADC0_OUT. */
    APX_MUX2_URT4_TX,                       /*!< CCL MUX2 is from URT4_TX. */
    APX_MUX2_SPI0_CLK,                      /*!< CCL MUX2 is from SPI0_CLK. */
    APX_MUX2_TM36_OC2,                      /*!< CCL MUX2 is from TM36_OC2. */
    APX_MUX2_TM20_OC00,                     /*!< CCL MUX2 is from TM20_OC00. */
    APX_MUX2_SDT_P0,                        /*!< CCL MUX2 is from SDT_P0. */
    APX_MUX2_OBM_I1,                        /*!< CCL MUX2 is from OBM_I1. */
} APX_CCL_MUX2Def;

/** 
 * @enum		APX_CCL_MUX1Def
 * @brief		CCL IN1 input Mux select
 */        
typedef enum 
{
    APX_MUX1_DISABLE = 0,                   /*!< Disable CCL MUX1. */
    APX_MUX1_CCL_SEQ,                       /*!< CCL MUX1 is from CCLx_SEQ. */
    APX_MUX1_CCL_AO,                        /*!< CCL MUX1 is from CCLx_AO. */
    APX_MUX1_PB3,                           /*!< CCL MUX1 is from PB3. */
    APX_MUX1_PA9,                           /*!< CCL MUX1 is from PA9. */
    APX_MUX1_PB1,                           /*!< CCL MUX1 is from PB1. */
    APX_MUX1_PB9,                           /*!< CCL MUX1 is from PB9. */
    APX_MUX1_PE1,                           /*!< CCL MUX1 is from PE1. */
    APX_MUX1_CMP1_OUT,                      /*!< CCL MUX1 is from CMP1_OUT. */
    APX_MUX1_URT1_TX,                       /*!< CCL MUX1 is from URT1_TX. */
    APX_MUX1_SPI0_MISO,                     /*!< CCL MUX1 is from SPI0_MISO(output). */
    APX_MUX1_TM36_OC10,                     /*!< CCL MUX1 is from TM36_OC10. */
    APX_MUX1_TM26_OC10,                     /*!< CCL MUX1 is from TM26_OC10. */
    APX_MUX1_SDT_I1,                        /*!< CCL MUX1 is from SDT_I1. */
    APX_MUX1_OBM_I0,                        /*!< CCL MUX1 is from OBM_I0. */
} APX_CCL_MUX1Def;

/** 
 * @enum		APX_CCL_MUX0Def
 * @brief		CCL IN0 input Mux select
 */        
typedef enum 
{
    APX_MUX0_DISABLE = 0,                   /*!< Disable CCL MUX0. */
    APX_MUX0_CCL_SEQ,                       /*!< CCL MUX0 is from CCLx_SEQ. */
    APX_MUX0_CCL_AO,                        /*!< CCL MUX0 is from CCLx_AO. */
    APX_MUX0_PB11,                          /*!< CCL MUX0 is from PB11. */
    APX_MUX0_PA8,                           /*!< CCL MUX0 is from PA8. */
    APX_MUX0_PB0,                           /*!< CCL MUX0 is from PB0. */
    APX_MUX0_PB8,                           /*!< CCL MUX0 is from PB8. */
    APX_MUX0_PE0,                           /*!< CCL MUX0 is from PE0. */
    APX_MUX0_CMP0_OUT,                      /*!< CCL MUX0 is from CMP0_OUT. */
    APX_MUX0_URT0_TX,                       /*!< CCL MUX0 is from URT0_TX. */
    APX_MUX0_SPI0_MOSI,                     /*!< CCL MUX0 is from SPI0_MOSI(output). */
    APX_MUX0_TM36_OC00,                     /*!< CCL MUX0 is from TM36_OC00. */
    APX_MUX0_TM26_OC00,                     /*!< CCL MUX0 is from TM26_OC00. */
    APX_MUX0_SDT_I0,                        /*!< CCL MUX0 is from SDT_I0. */
    APX_MUX0_OBM_P0,                        /*!< CCL MUX0 is from OBM_P0. */
} APX_CCL_MUX0Def;
#endif


/** 
 * @enum		APX_SDT_OuptuModeDef
 * @brief		SDT output mode definition
 */        
typedef enum 
{
    APX_SDT_NormalOutput = 0,               /*!< Normal : signal directly output. */
    APX_SDT_ToggleOutput,                   /*!< Toggle : output toggle by detect event. */
} APX_SDT_OuptuModeDef;

/** 
 * @enum		APX_SDT_E1SELSrcDef
 * @brief		APX SDT internal event-1 source definition
 */        
typedef enum 
{
    APX_E1SEL_STR_I0 = 0,                   /*!< SDT internal event-1 output source from SDT_I0. */
    APX_E1SEL_STR_I1,                       /*!< SDT internal event-1 output source from SDT_I1. */
} APX_SDT_E1SELSrcDef;


/** 
 * @enum		APX_E0NSDef
 * @brief		SDT internal event-0 output inactive trigger source select
 */        
typedef enum 
{
    APX_E0NS_PROC0 = 0,                     /*!< idle state detect event. */
    APX_E0NS_PROC1,                         /*!< state procedure-1 detect event. */
    APX_E0NS_PROC2,                         /*!< state procedure-2 detect event. */
    APX_E0NS_PROC3,                         /*!< state procedure-3 detect event. */
    APX_E0NS_PROC4,                         /*!< state procedure-4 detect event. */
    APX_E0NS_PROC5,                         /*!< state procedure-5 detect event. */
} APX_E0NSDef;

/** 
 * @enum		APX_E0ASDef
 * @brief		SDT internal event-0 output active trigger source select
 */        
typedef enum 
{
    APX_E0AS_DISABLE = 0,                   /*!< idle state detect event. */
    APX_E0AS_PROC1,                         /*!< state procedure-1 detect event. */
    APX_E0AS_PROC2,                         /*!< state procedure-2 detect event. */
    APX_E0AS_PROC3,                         /*!< state procedure-3 detect event. */
    APX_E0AS_PROC4,                         /*!< state procedure-4 detect event. */
    APX_E0AS_PROC5,                         /*!< state procedure-5 detect event. */
} APX_E0ASDef;

/** 
 * @enum		APX_P0SrcDef
 * @brief		SDT output pin SDT_P0 source select.
 */        
typedef enum 
{
    APX_P0_PROC0    = 0x0,                  /*!< state procedure-0 detect event. */
    APX_P0_PROC1    = 0x1,                  /*!< state procedure-1 detect event. */
    APX_P0_PROC2    = 0x2,                  /*!< state procedure-2 detect event. */
    APX_P0_PROC3    = 0x3,                  /*!< state procedure-3 detect event. */
    APX_P0_PROC4    = 0x4,                  /*!< state procedure-4 detect event. */
    APX_P0_PROC5    = 0x5,                  /*!< state procedure-5 detect event. */
    APX_P0_E0       = 0x8,                  /*!< state P0_E0 detect event. */
    APX_P0_E1       = 0x9,                  /*!< state P0_E1 detect event. */
    APX_P0_E2       = 0xA,                  /*!< state P0_E2 detect event. */
} APX_P0SrcDef;


/** 
 * @enum		APX_TestOutputMode
 * @brief		SDT test output mode.
 */        
typedef enum 
{
    APX_GENOutput_Disable  = 0x0,           /*!< Output mode is disable. */
    APX_GENOutput_PROC1    = 0x1,           /*!< Output mode is MIPI high speed mode request. */
    APX_GENOutput_PROC2    = 0x2,           /*!< Output mode is MIPI bus turn around. */
    APX_GENOutput_PROC3    = 0x3,           /*!< Output mode is MIPI escape mode request. */
} APX_TestOutputMode;


/**
 * @name	Function announce
 *   		
 */ 
///@{  
void APX_CCLTruthTable_Select(CCL_Struct* CCLx, APX_TruthTableDef TFunc);
void APX_CCLTruthTable_Cmd(CCL_Struct* CCLx, FunctionalState NewState);
///@{  

///@}
DRV_Return APX_GetCCLxOutputState(CCL_Struct* CCLx);
void APX_SetCCLSnState(CCL_Struct* CCLx, APX_CCLx_SQIN CCLS0Src);
void APX_InverseCCLOutput_Cmd(CCL_Struct* CCLx, FunctionalState NewState);
void APX_SetCCLIntClockDivider(CCL_Struct* CCLx, APX_INTClockDivDef INTClockSrc);
void APX_SQSEL_Select(CCL_Struct* CCLx, APX_SQLogicModeSel INTClockSrc);
void APX_EDSEL_Select(CCL_Struct* CCLx, APX_EdgeDetectSel EdgeSel);
void APX_SetFilterFunction(CCL_Struct* CCLx, APX_CCLFilterDef FilterDef);
void APX_CCL_Cmd(CCL_Struct* CCLx, FunctionalState NewState);
///@{  

///@}
void APX_CCLMUX2_Select(CCL_Struct* CCLx, APX_CCL_MUX2Def MUX2Sel);
void APX_CCLMUX1_Select(CCL_Struct* CCLx, APX_CCL_MUX1Def MUX1Sel);
void APX_CCLMUX0_Select(CCL_Struct* CCLx, APX_CCL_MUX0Def MUX0Sel);
///@}

///@{
void APX_SDTUploadPSTA(uint8_t PSTAInit);
void APX_E1SEL_Select(APX_SDT_E1SELSrcDef Event1Src);
void APX_E0NS_Select(APX_E0NSDef InactiveSel);
void APX_E0AS_Select(APX_E0ASDef ActiveSel);
void APX_SDTOutputSource_Select(APX_P0SrcDef OutputSrcDef);
void APX_SDTOutputMode_Select(APX_SDT_OuptuModeDef PMDSSel);
void APX_SetSDTIntClockDivider(APX_INTClockDivDef INTClockSrc);
void APX_SDT_Cmd(FunctionalState NewState);
///@}

///@{
void APX_SetEndOfPROC4(uint8_t INTLevel);
void APX_SetEndOfPROC5(uint8_t INTLevel);
void APX_PROC4LineState_Init(uint16_t PROC4LineState);
void APX_PROC5LineState_Init(uint16_t PROC5LineState);
///@}

///@{
void APX_IT_Config(APX_Struct* APXx, uint32_t ITsrc, FunctionalState NewState);
void APX_ITEA_Cmd(APX_Struct* APXx, FunctionalState NewState);
DRV_Return APX_GetSingleFlagStatus(APX_Struct* APXx, uint32_t ITSrc);
uint32_t APX_GetAllFlagStatus(APX_Struct* APXx);
void APX_ClearFlag(APX_Struct* APXx, uint32_t APX_ITSrc);
///@}

#ifdef __cplusplus
}
#endif

#endif

