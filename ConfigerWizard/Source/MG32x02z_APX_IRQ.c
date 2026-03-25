
/**
 ******************************************************************************
 *
 * @file        MG32x02z_APX_IRQ.c
 * @brief       The APX Interrupt Request Handler C file.
 *
 * @par         Project
 *              MG32x02z
 * @version     V1.00
 * @date        2017/03/28
 * @author      Megawin Software Center
 * @copyright   Copyright (c) 2017 MegaWin Technology Co., Ltd.
 *              All rights reserved.
 *  
 ******************************************************************************* 
 * @par Disclaimer
 * The Demo software is provided "AS IS" without any warranty, either
 * expressed or implied, including, but not limited to, the implied warranties
 * of merchantability and fitness for a particular purpose. The author will
 * not be liable for any special, incidental, consequential or indirect
 * damages due to loss of data or any other reason.
 * These statements agree with the world wide and local dictated laws about
 * authorship and violence against these laws.
 *******************************************************************************
 *******************************************************************************
 */
// <<< Use Configuration Wizard in Context Menu >>>


// <<< end of configuration section >>>    



#include "MG32x02z_APX_DRV.h"


/**
 *******************************************************************************
 * @brief	    APX interrupt function.
 * @details     
 * @return      
 * @exception   No
 * @note
 * @par         Example
 * @code
 * @endcode
 *******************************************************************************
 */
__weak void APX_IRQ(void)
{
    
    // CCL0F
    if (APX_GetSingleFlagStatus(APX, APX_CCL0F) == DRV_Happened)
    {
        // CCL-0 output low-to-high detect flag. 
        // To do...
        
        APX_ClearFlag (APX, APX_CCL0F);
    }
    // CCL1F
    if (APX_GetSingleFlagStatus(APX, APX_CCL1F) == DRV_Happened)
    {
        // CCL-1 output low-to-high detect flag. 
        // To do...
        
        APX_ClearFlag (APX, APX_CCL1F);
    }
  
    // SDTF5
    if (APX_GetSingleFlagStatus(APX, APX_SDTF5) == DRV_Happened)
    {
        // SDT state procedures-5 detect flag. 
        // To do...
        
        APX_ClearFlag (APX, APX_SDTF5);
    }
    // SDTF4
    if (APX_GetSingleFlagStatus(APX, APX_SDTF4) == DRV_Happened)
    {
        // SDT state procedures-4 detect flag. 
        // To do...
        
        APX_ClearFlag (APX, APX_SDTF4);
    }
    // SDTF3
    if (APX_GetSingleFlagStatus(APX, APX_SDTF3) == DRV_Happened)
    {
        // SDT state procedures-3 detect flag. 
        // To do...
        
        APX_ClearFlag (APX, APX_SDTF3);
    }
    // SDTF2
    if (APX_GetSingleFlagStatus(APX, APX_SDTF2) == DRV_Happened)
    {
        // SDT state procedures-2 detect flag. 
        // To do...
        
        APX_ClearFlag (APX, APX_SDTF2);
    }
    // SDTF1
    if (APX_GetSingleFlagStatus(APX, APX_SDTF1) == DRV_Happened)
    {
        // SDT state procedures-1 detect flag. 
        // To do...
        
        APX_ClearFlag (APX, APX_SDTF1);
    }
    // SDTF0
    if (APX_GetSingleFlagStatus(APX, APX_SDTF0) == DRV_Happened)
    {
        // SDT state procedures-0 detect flag. 
        // To do...
        
        APX_ClearFlag (APX, APX_SDTF0);
    }



}



