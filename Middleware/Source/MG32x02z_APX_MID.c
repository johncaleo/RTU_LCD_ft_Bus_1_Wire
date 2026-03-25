/**
 ******************************************************************************
 *
 * @file        MG32x02z_APX_MID.c
 *
 * @brief       This file provides firmware functions to manage the following 
 *              functionalities of the APX peripheral:
 *
 * @par         Project
 *              MG32x02z
 * @version     V1.01
 * @date        2020/07/06
 * @author      Megawin Software Center
 * @copyright   Copyright (c) 2016 MegaWin Technology Co., Ltd.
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



#include "MG32x02z_APX_MID.h"




 /**
 * @name	Initial/Deinitial APX's CCL with CCL_HandleTypeDef
 *   		
 */ 
///@{ 
/**
 *******************************************************************************
 * @brief       Initializes the APX's CCL peripheral and regular group according to
 *              parameters specified in structure "CCL_HandleTypeDef".
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		  MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    CCL_HandleTypeDef mCCL;
    
    mCCL.Instance                   = CCL0;
    mCCL.TruthTable                 = APX_3IN_AND;                  // "AND" gate with 3 line input.
    mCCL.CCL_INTClockDivision       = CCL_INTERNALCLOCK_DIV1;       // CCL internal clock divide 1.
    mCCL.MUX0Input                  = CCLx_MUX0_IN5;                // CCL IN0 input MUX select PB0 signal.
    mCCL.MUX1Input                  = CCLx_MUX1_IN5;                // CCL IN1 input MUX select PB1 signal.
    mCCL.MUX2Input                  = CCLx_MUX2_IN5;                // CCL IN2 input MUX select PB2 signal.
    mCCL.CCL_SQIN                   = CCL_SQIN_1;                   // CCL sequential logic input is '1'.
    mCCL.SEQMode                    = CCL_SQSEL_DISABLE;            // Disable SQSEL effect.
    mCCL.EdgeDetectMode             = CCL_DISABLE_DETECTOR;         // Disable edge detect.
    mCCL.OutputSync                 = APX_DISABLE_SYNCHRONIZE;      // Bypass.
    mCCL.OutputPol                  = CCL_OUTPUTPOL_NONINVERTED;    // CCL output on GPIO isn't inverted.
    
    MID_APX_CCL_Init(&mCCL);
 
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_CCL_Init(CCL_HandleTypeDef* mCCL)
{
    uint32_t tmpREG;
    
    /* Check APX handle */
    if(mCCL == NULL) 
    {
        return MID_FAILURE;
    }
    else
    {
        /* Init the low level hardware : SYSCFG to access CCL */
        MID_APX_CCL_MspInit(mCCL);
        
        /* Change APX peripheral state */
        mCCL->State = MID_CCL_STATE_BUSY;
    
        // ------------------------------------------------------------------------
        /* Config of APX parameters:                                              */
        // ------------------------------------------------------------------------
        // Config CCL input mux
        tmpREG = mCCL->MUX0Input                    | 
                 mCCL->MUX1Input                    | 
                 mCCL->MUX2Input;
        mCCL->Instance->CCLx1.W = tmpREG;
                 
        // Config CCL base parameters
        tmpREG = (mCCL->TruthTable << 16)           | 
                 mCCL->CCL_INTClockDivision         | 
                 mCCL->CCL_SQIN                     | 
                 mCCL->SEQMode                      | 
                 mCCL->EdgeDetectMode               | 
                 mCCL->OutputSync                   | 
                 mCCL->OutputPol; 
        // initial CCLx0 + enable truth table 
        mCCL->Instance->CCLx0.W = tmpREG | APX_CCL00_CCL0_TEN_enable_w;
        
        /* Initialize the APX state*/
        mCCL->State = MID_CCL_STATE_READY;
    }
    
    /* Return function status */
    return MID_SUCCESS;
}

/**
 *******************************************************************************
 * @brief       Deinitialize the APX'S CCL peripheral registers to their default reset
 *         		values, with deinitialization of the APX MSP.
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    CCL_HandleTypeDef mCCL;
 
    MID_APX_CCL_DeInit(&mCCL);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_CCL_DeInit(CCL_HandleTypeDef* mCCL)
{

    /* Process locked */
    __MID_LOCK(mCCL);

    /* Check the APX handle allocation and lock status */
    if(mCCL == NULL) 
    {
        return MID_FAILURE;
    }
    else
    {
        /* 1. Disable APX */
        __DRV_APX_CCL_DISABLE(mCCL);

        /* 2. Reset APX register */
        mCCL->Instance->CCLx0.W = (0x00000000U);
        mCCL->Instance->CCLx1.W = (0x00000000U);

        /* DeInit the low level hardware: GPIO, CLOCK and NVIC */
        MID_APX_CCL_MspDeInit(mCCL);

        /* Set APX state */
        mCCL->State = MID_CCL_STATE_RESET;
    }

    /* Process unlocked */
    __MID_UNLOCK(mCCL);

    /* Return function status */
    return MID_SUCCESS;
}

/**
 *******************************************************************************
 * @brief       Initializes the APX Base MSP.
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_CCL_MspInit(CCL_HandleTypeDef* mCCL)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(mCCL);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_CCL_MspInit could be implemented in the user file
   */
}

/**
 *******************************************************************************
 * @brief       DeInitializes APX Base MSP.
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_CCL_MspDeInit(CCL_HandleTypeDef* mCCL)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(mCCL);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_CCL_MspDeInit could be implemented in the user file
   */
}
///@} 


/**
 * @name	APX_Exported_Functions_Group I/O operation functions 
 *   		
 */ 
///@{ 
/**
 *******************************************************************************
 * @brief       Start the CCL 
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    MID_APX_CCL_Start(&mCCL);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_CCL_Start(CCL_HandleTypeDef* mCCL)
{
    
    /* Check the APX handle allocation and lock status */
    if(mCCL == NULL)
    {
        return MID_FAILURE;
    }
    else
    {

        if(mCCL->State == MID_CCL_STATE_READY)
        {
            /* Enable the selected CCL */
            __DRV_APX_CCL_ENABLE(mCCL);

            /* Set MID APX handle state */
            mCCL->State = MID_CCL_STATE_READY;
        }
        else
        {
            return MID_FAILURE;
        }
    }
    
    return MID_SUCCESS;
}


/**
 *******************************************************************************
 * @brief       Stop the CCL 
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    MID_APX_CCL_Stop(&mCCL);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_CCL_Stop(CCL_HandleTypeDef* mCCL)
{
    
    /* Check the APX handle allocation and lock status */
    if(mCCL == NULL)
    {
        return MID_FAILURE;
    }
    else
    {
        /* Stop potential conversion on going, on regular group */
        __DRV_APX_CCL_DISABLE(mCCL);
        
        /* Set APX state */
        mCCL->State = MID_CCL_STATE_READY;
    }
    
    return MID_SUCCESS;
}

/**
 *******************************************************************************
 * @brief       Enables the interrupt and starts the CCL
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		MID_StatusTypeDef
 * @par         Example
 * @code
    MID_APX_CCL_Start_IT(&mCCL);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_CCL_Start_IT(CCL_HandleTypeDef* mCCL)
{
    
    /* Check the APX handle allocation and lock status */
    if(mCCL == NULL)
    {
        return MID_FAILURE;
    }
    else
    {
        /* Start & Enable CCLx */
        MID_APX_CCL_Start(mCCL);
        
        if(mCCL->State == MID_CCL_STATE_READY)
        {
            /* Enable peripheral CCLx IT */
            if(mCCL->Instance == CCL0)
            {
                __DRV_APX_ENABLE_IT(APX_IT_CCL0);
                __DRV_APX_ENABLE_ITEA();
            }
            else if(mCCL->Instance == CCL1)
            {
                __DRV_APX_ENABLE_IT(APX_IT_CCL1);
                __DRV_APX_ENABLE_ITEA();
            }
            else
            {
                return MID_FAILURE;
            }
        }
        else
        {
            return MID_FAILURE;
        }
    }
    
    return MID_SUCCESS;
}

/**
 *******************************************************************************
 * @brief       Stop CCL interruption.
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    CCL_HandleTypeDef mCCL;
 
    MID_APX_CCL_Stop_IT(&mCCL);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_CCL_Stop_IT(CCL_HandleTypeDef* mCCL)
{

    /* Process locked */
    __MID_LOCK(mCCL);

    /* Disable interrupt */
    if(mCCL->State == MID_CCL_STATE_READY)
    {
        if(mCCL->State == MID_CCL_STATE_READY)
        {
            /* Enable peripheral CCLx IT */
            if(mCCL->Instance == CCL0)
            {
                __DRV_APX_DISABLE_IT(APX_IT_CCL0);
            }
            else if(mCCL->Instance == CCL1)
            {
                __DRV_APX_DISABLE_IT(APX_IT_CCL1);
            }
            else
            {
                return MID_FAILURE;
            }
        }
        else
        {
            return MID_FAILURE;
        }
    }
    else
    {
        return MID_FAILURE;
    }
    

    // disable ITEA
    if((APX->INT.W & (0xFFFFFFFE)) == 0x00000000U)
        __DRV_APX_DISABLE_ITEA();
    
    /* Stop CCL */
    MID_APX_CCL_Stop(mCCL);
    
    /* Process unlocked */
    __MID_UNLOCK(mCCL);

    /* Return function status */
    return MID_SUCCESS;
}
///@} 



 /**
 * @name	Initial/Deinitial APX's SDT with SDT_HandleTypeDef
 *   		
 */ 
///@{ 
/**
 *******************************************************************************
 * @brief       Initializes the APX's SDT peripheral and regular group according to
 *              parameters specified in structure "SDT_HandleTypeDef".
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		  MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    SDT_HandleTypeDef mSDT;
    
    mSDT.Instance                   = APX;                          // SDT base address
    mSDT.Event1Source               = SDT_DATA_SDT_I0;              // SDT date from SDT_I0 line.
    mSDT.nSS_StartState             = SDT_End_PROC3;                // SDT receive data from PROC3.
    mSDT.nSS_EndState               = SDT_End_PROC0;                // End SDT receiving at PROC0
    mSDT.InitOutputState            = SDT_P0_INIT_0;                // SDT_P0 initial state is '0'.
    mSDT.OutputEventSource          = SDT_OUTPUT_PROC3;             // SDT_P0 will output when SDT receive PROC3.
    mSDT.OutputMode                 = SDT_NORMAL_OUTPUT;            // SDT_P0 is normal output.
    mSDT.SDT_INTClockDivision       = SDT_INTERNALCLOCK_DIV1;       // SDT internal clock divide 1.
    // mSDT.PROC4_EndIndex             = 4;                            // SDT_P0 will output when receive PROC4 4th state.
    // mSDT.UserDefPROC4               = 0x0100;                       // PROC4 state.
    // mSDT.PROC5_EndIndex             = 4;                            // SDT_P0 will output when receive PROC5 4th state.
    // mSDT.UserDefPROC5               = 0x0066;                       // PROC5 state.
    
    MID_APX_SDT_Init(&mSDT);
 
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_SDT_Init(SDT_HandleTypeDef* mSDT)
{
    uint32_t tmpREG;
    
    /* Check APX handle */
    if(mSDT == NULL) 
    {
        return MID_FAILURE;
    }
    else
    {
        /* Init the low level hardware : SYSCFG to access SDT */
        MID_APX_SDT_MspInit(mSDT);
        
        /* Change APX peripheral state */
        mSDT->State = MID_SDT_STATE_BUSY;
    
        // ------------------------------------------------------------------------
        /* Config of APX parameters:                                              */
        // ------------------------------------------------------------------------
        // Config SDT 
        tmpREG = mSDT->Event1Source                 | 
                 mSDT->nSS_StartState               | 
                 mSDT->nSS_EndState                 |
                 mSDT->InitOutputState              |
                 mSDT->OutputEventSource            |
                 mSDT->OutputMode                   |
                 mSDT->SDT_INTClockDivision;
        
        APX->SDT0.W = tmpREG | APX_SDT0_SDT_LCK_un_locked_w;
                 
        // Config SDT PROC4/PROC5 parameters
        tmpREG = (mSDT->PROC4_EndIndex << 12)       | 
                 (mSDT->UserDefPROC4 & 0x3FF)       | 
                 (mSDT->PROC5_EndIndex << 28)       |
                 ((mSDT->UserDefPROC5 & 0x3FF) << 16); 
                 
         APX->SDT1.W = tmpREG;

        
        /* Initialize the APX state*/
        mSDT->State = MID_SDT_STATE_READY;
    }
    
    /* Return function status */
    return MID_SUCCESS;
}

/**
 *******************************************************************************
 * @brief       Deinitialize the APX'S SDT peripheral registers to their default reset
 *         		values, with deinitialization of the APX MSP.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    SDT_HandleTypeDef mSDT;
 
    MID_APX_DeInit(&mSDT);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_SDT_DeInit(SDT_HandleTypeDef* mSDT)
{

    /* Process locked */
    __MID_LOCK(mSDT);

    /* Check the APX handle allocation and lock status */
    if(mSDT == NULL) 
    {
        return MID_FAILURE;
    }
    else
    {
        /* 1. Disable APX */
        __DRV_APX_SDT_DISABLE(mSDT);

        /* 2. Reset APX register */
        APX->SDT0.W = (0x00000000U);
        APX->SDT1.W = (0x00000000U);

        /* DeInit the low level hardware: GPIO, CLOCK and NVIC */
        MID_APX_SDT_MspDeInit(mSDT);

        /* Set APX state */
        mSDT->State = MID_SDT_STATE_RESET;
    }

    /* Process unlocked */
    __MID_UNLOCK(mSDT);

    /* Return function status */
    return MID_SUCCESS;
}

/**
 *******************************************************************************
 * @brief       Initializes the APX Base MSP.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_SDT_MspInit(SDT_HandleTypeDef* mSDT)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(mSDT);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_SDT_MspInit could be implemented in the user file
   */
}

/**
 *******************************************************************************
 * @brief       DeInitializes APX Base MSP.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_SDT_MspDeInit(SDT_HandleTypeDef* mSDT)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(mSDT);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_SDT_MspDeInit could be implemented in the user file
   */
}
///@} 


/**
 * @name	APX_Exported_Functions_Group I/O operation functions 
 *   		
 */ 
///@{ 
/**
 *******************************************************************************
 * @brief       Start the SDT 
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    MID_APX_Start(&mSDT);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_SDT_Start(SDT_HandleTypeDef* mSDT)
{
    
    /* Check the APX handle allocation and lock status */
    if(mSDT == NULL)
    {
        return MID_FAILURE;
    }
    else
    {

        if(mSDT->State == MID_SDT_STATE_READY)
        {
            /* Enable the selected SDT */
            __DRV_APX_SDT_ENABLE(mSDT);

            /* Set MID APX handle state */
            mSDT->State = MID_SDT_STATE_READY;
        }
        else
        {
            return MID_FAILURE;
        }
    }
    
    return MID_SUCCESS;
}


/**
 *******************************************************************************
 * @brief       Stop & Disable the SDT 
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    MID_APX_Stop(&mSDT);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_SDT_Stop(SDT_HandleTypeDef* mSDT)
{
    
    /* Check the APX handle allocation and lock status */
    if(mSDT == NULL)
    {
        return MID_FAILURE;
    }
    else
    {
        /* Stop potential conversion on going, on regular group */
        __DRV_APX_SDT_DISABLE(mSDT);
        
        /* Set APX state */
        mSDT->State = MID_SDT_STATE_READY;
    }
    
    return MID_SUCCESS;
}

/**
 *******************************************************************************
 * @brief       Enables the interrupt and starts the SDT
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @param[in]   SDT_IT_PROCx : specifies SDT PROCx selection
 *  @arg\b      APX_IT_PROC0 : SDT state procedure-0 detect
 *  @arg\b      APX_IT_PROC1 : SDT state procedure-1 detect
 *  @arg\b      APX_IT_PROC2 : SDT state procedure-2 detect
 *  @arg\b      APX_IT_PROC3 : SDT state procedure-3 detect
 *  @arg\b      APX_IT_PROC4 : SDT state procedure-4 detect
 *  @arg\b      APX_IT_PROC5 : SDT state procedure-5 detect
 * @return		MID_StatusTypeDef
 * @par         Example
 * @code
    MID_APX_Start_IT(&mSDT);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_SDT_Start_IT(SDT_HandleTypeDef* mSDT, uint32_t SDT_IT_PROCx)
{
    
    /* Check the APX handle allocation and lock status */
    if(mSDT == NULL)
    {
        return MID_FAILURE;
    }
    else
    {
        /* Start & Enable SDTx */
        MID_APX_SDT_Start(mSDT);
        
        /* Enable interrupt */
        __DRV_APX_ENABLE_IT(SDT_IT_PROCx);
        __DRV_APX_ENABLE_ITEA();
    }
    
    return MID_SUCCESS;
}

/**
 *******************************************************************************
 * @brief       Stop SDT interruption.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @param[in]   SDT_IT_PROCx : specifies SDT PROCx selection
 *  @arg\b      APX_IT_PROC0 : SDT state procedure-0 detect
 *  @arg\b      APX_IT_PROC1 : SDT state procedure-1 detect
 *  @arg\b      APX_IT_PROC2 : SDT state procedure-2 detect
 *  @arg\b      APX_IT_PROC3 : SDT state procedure-3 detect
 *  @arg\b      APX_IT_PROC4 : SDT state procedure-4 detect
 *  @arg\b      APX_IT_PROC5 : SDT state procedure-5 detect
 * @return		MID_StatusTypeDef
 * @note 
 * @par         Example
 * @code
    SDT_HandleTypeDef mSDT;
 
    MID_APX_Stop_IT(&mSDT);
 * @endcode
 *******************************************************************************
 */
MID_StatusTypeDef MID_APX_SDT_Stop_IT(SDT_HandleTypeDef* mSDT, uint32_t SDT_IT_PROCx)
{

    /* Process locked */
    __MID_LOCK(mSDT);

    /* Disable interrupt */
    if(mSDT->State == MID_SDT_STATE_READY)
    {
        __DRV_APX_DISABLE_IT(SDT_IT_PROCx);
    }
    else
    {
        return MID_FAILURE;
    }
    

    // disable ITEA
    if((APX->INT.W & (0xFFFFFFFE)) == 0x00000000U)
        __DRV_APX_DISABLE_ITEA();
    
    /* Stop SDT */
    MID_APX_SDT_Stop(mSDT);
    
    /* Process unlocked */
    __MID_UNLOCK(mSDT);

    /* Return function status */
    return MID_SUCCESS;
}
///@} 



/**
 * @name	APX_Exported_Functions_Group Peripheral State functions
 *   		
 */ 
///@{ 
/**
 *******************************************************************************
 * @brief       Handles APX CCL interrupt request.  
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		None
 * @note 
 * @par         Example
 * @code
    CCL_HandleTypeDef mCCL;
 
    MID_APX_IRQHandler(&mCCL);
 * @endcode
 *******************************************************************************
 */
void MID_APX_CCL_IRQHandler(CCL_HandleTypeDef* mCCL)
{
    /* ========== Check APX flag ========== */
    if((__DRV_APX_GET_FLAG(APX_CCL0_FLAG)) && (__DRV_APX_GET_IT_SOURCE(APX_IT_CCL0)))
    {
        /* Clear APX Exti pending bit */
        __DRV_APX_CLEAR_FLAG(APX_CCL0_FLAG);
        
        /* APX trigger user callback */
        MID_APX_CCL0_TriggerCallback(mCCL);    
    }
    else if((__DRV_APX_GET_FLAG(APX_CCL1_FLAG)) || (__DRV_APX_GET_IT_SOURCE(APX_IT_CCL0)))
    {
        /* Clear APX Exti pending bit */
        __DRV_APX_CLEAR_FLAG(APX_CCL1_FLAG);
        
        /* APX trigger user callback */
        MID_APX_CCL1_TriggerCallback(mCCL);    
    }

}

/**
 *******************************************************************************
 * @brief       Handles APX SDT interrupt request.  
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 * @note 
 * @par         Example
 * @code
    CCL_HandleTypeDef mCCL;
 
    MID_APX_IRQHandler(&mCCL);
 * @endcode
 *******************************************************************************
 */
void MID_APX_SDT_IRQHandler(SDT_HandleTypeDef* mSDT)
{
    /* ========== Check APX flag ========== */
//    if((__DRV_APX_GET_FLAG(APX_SDT_PROC0_EVENT)) && (__DRV_APX_GET_IT_SOURCE(APX_IT_PROC0)))
//    {
//        /* Clear APX Exti pending bit */
//        __DRV_APX_CLEAR_FLAG(APX_SDT_PROC0_EVENT);
//        
//        /* APX trigger user callback */
//        MID_APX_SDT_PROC0_TriggerCallback(mSDT);    
//    }
//    else if((__DRV_APX_GET_FLAG(APX_SDT_PROC1_EVENT)) && (__DRV_APX_GET_IT_SOURCE(APX_IT_PROC1)))
//    {
//        /* Clear APX Exti pending bit */
//        __DRV_APX_CLEAR_FLAG(APX_SDT_PROC1_EVENT);
//        
//        /* APX trigger user callback */
//        MID_APX_SDT_PROC1_TriggerCallback(mSDT);    
//    }
//    else if((__DRV_APX_GET_FLAG(APX_SDT_PROC2_EVENT)) && (__DRV_APX_GET_IT_SOURCE(APX_IT_PROC2)))
//    {
//        /* Clear APX Exti pending bit */
//        __DRV_APX_CLEAR_FLAG(APX_SDT_PROC2_EVENT);
//        
//        /* APX trigger user callback */
//        MID_APX_SDT_PROC2_TriggerCallback(mSDT);    
//    }
//    else if((__DRV_APX_GET_FLAG(APX_SDT_PROC3_EVENT)) && (__DRV_APX_GET_IT_SOURCE(APX_IT_PROC3)))
//    {
//        /* Clear APX Exti pending bit */
//        __DRV_APX_CLEAR_FLAG(APX_SDT_PROC3_EVENT);
//        
//        /* APX trigger user callback */
//        MID_APX_SDT_PROC3_TriggerCallback(mSDT);    
//    }
//    else if((__DRV_APX_GET_FLAG(APX_SDT_PROC4_EVENT)) && (__DRV_APX_GET_IT_SOURCE(APX_IT_PROC4)))
//    {
//        /* Clear APX Exti pending bit */
//        __DRV_APX_CLEAR_FLAG(APX_SDT_PROC4_EVENT);
//        
//        /* APX trigger user callback */
//        MID_APX_SDT_PROC4_TriggerCallback(mSDT);    
//    }
//    else if((__DRV_APX_GET_FLAG(APX_SDT_PROC5_EVENT)) && (__DRV_APX_GET_IT_SOURCE(APX_IT_PROC5)))
//    {
//        /* Clear APX Exti pending bit */
//        __DRV_APX_CLEAR_FLAG(APX_SDT_PROC5_EVENT);
//        
//        /* APX trigger user callback */
//        MID_APX_SDT_PROC5_TriggerCallback(mSDT);    
//    }

}


/**
 *******************************************************************************
 * @brief       Return the output level (high or low) of the selected APX CCL. 
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		Returns the selected CCL output level: CCL_OUTPUTLEVEL_LOW or CCL_OUTPUTLEVEL_HIGH.
 * @note 
 * @par         Example
 * @code
 
    MID_APX_CCL_GetOutputLevel(&mCCL);
 * @endcode
 *******************************************************************************
 */
uint32_t MID_APX_CCL_GetOutputLevel(CCL_HandleTypeDef* mCCL)
{
    uint32_t STABITDef=0x00000000U;
    
    if(mCCL->Instance == CCL0)
        STABITDef = APX->STA.W & APX_STA_CCL0_OUT_mask_w;
    else if(mCCL->Instance == CCL1)
        STABITDef = APX->STA.W & APX_STA_CCL1_OUT_mask_w;
    
    if(STABITDef != 0U)
    {
        return(CCL_OUTPUTLEVEL_HIGH);
    }
    return(CCL_OUTPUTLEVEL_LOW);
}


/**
 *******************************************************************************
 * @brief       APX CCL0 callback.
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_CCL0_TriggerCallback(CCL_HandleTypeDef* mCCL)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(mCCL);
    /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_CCL0_TriggerCallback could be implemented in the user file
    */
}

/**
 *******************************************************************************
 * @brief       APX CCL1 callback.
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_CCL1_TriggerCallback(CCL_HandleTypeDef* mCCL)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(mCCL);
    /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_CCL1_TriggerCallback could be implemented in the user file
    */
}


/**
 *******************************************************************************
 * @brief       APX SDT PROC0 callback.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_SDT_PROC0_TriggerCallback(SDT_HandleTypeDef* mSDT)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(mSDT);
    /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_SDT_PROC0_TriggerCallback could be implemented in the user file
    */
}


/**
 *******************************************************************************
 * @brief       APX SDT PROC1 callback.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_SDT_PROC1_TriggerCallback(SDT_HandleTypeDef* mSDT)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(mSDT);
    /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_SDT_PROC1_TriggerCallback could be implemented in the user file
    */
}

/**
 *******************************************************************************
 * @brief       APX SDT PROC2 callback.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_SDT_PROC2_TriggerCallback(SDT_HandleTypeDef* mSDT)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(mSDT);
    /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_SDT_PROC2_TriggerCallback could be implemented in the user file
    */
}

/**
 *******************************************************************************
 * @brief       APX SDT PROC3 callback.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_SDT_PROC3_TriggerCallback(SDT_HandleTypeDef* mSDT)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(mSDT);
    /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_SDT_PROC3_TriggerCallback could be implemented in the user file
    */
}

/**
 *******************************************************************************
 * @brief       APX SDT PROC4 callback.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_SDT_PROC4_TriggerCallback(SDT_HandleTypeDef* mSDT)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(mSDT);
    /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_SDT_PROC4_TriggerCallback could be implemented in the user file
    */
}

/**
 *******************************************************************************
 * @brief       APX SDT PROC5 callback.
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		None
 *******************************************************************************
 */
__weak void MID_APX_SDT_PROC5_TriggerCallback(SDT_HandleTypeDef* mSDT)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(mSDT);
    /* NOTE : This function Should not be modified, when the callback is needed,
            the MID_APX_SDT_PROC5_TriggerCallback could be implemented in the user file
    */
}

///@} 


/**
 * @name	APX_Exported_Functions_Group1 Peripheral State functions
 *   		
 */ 
///@{ 

/**
 *******************************************************************************
 * @brief       Return the APX state
 * @param[in]   mCCL : pointer to a CCL_HandleTypeDef
 * @return		APX state
 *******************************************************************************
 */
uint32_t MID_APX_CCL_GetState(CCL_HandleTypeDef* mCCL)
{
  /* Check the APX handle allocation */
  if(mCCL == NULL)
  {
    return MID_CCL_STATE_RESET;
  }

  return mCCL->State;
}


/**
 *******************************************************************************
 * @brief       Return the APX state
 * @param[in]   mSDT : pointer to a SDT_HandleTypeDef
 * @return		APX state
 *******************************************************************************
 */
uint32_t MID_APX_SDT_GetState(SDT_HandleTypeDef* mSDT)
{
  /* Check the APX handle allocation */
  if(mSDT == NULL)
  {
    return MID_CCL_STATE_RESET;
  }

  return mSDT->State;
}

///@}

