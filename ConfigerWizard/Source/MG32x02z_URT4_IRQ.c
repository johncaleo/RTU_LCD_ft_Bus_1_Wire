



/**
 ******************************************************************************
 *
 * @file        MG32x02z_URT4_IRQ.c
 * @brief       The demo URT IRQ C file.
 *
 * @par         Project
 *              MG32x02z
 * @version     V1.00
 * @date        2020/07/03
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



#include "MG32x02z__Common_DRV.H"
#include "MG32x02z_URT_DRV.H"


#if defined URT4_Base

#define URTX   URT4                       /*!< Deal with URT3 IRQ*/

/**
 *******************************************************************************
 * @brief	    URT3 interrupt function.
 * @details     
 * @return      
 * @exception   No
 * @note
 * @par         Example
 * @code
 * @endcode
 *******************************************************************************
 */
 __weak void URT4_IRQ(void)
{
    uint32_t URT_ITFlag;
    uint32_t data;
    
    
    URT_ITFlag = (URT_GetITAllFlagStatus(URTX) & URT_GetITStatus(URTX));
    
    
    if((URT_ITFlag & URT_IT_UG)==URT_IT_UG)
    {
        if((URT_ITFlag & URT_IT_BRT)==URT_IT_BRT)
        {
            // To do ......
            
            URT_ClearITFlag(URTX,URT_IT_BRT);
        }
    
        URT_ClearITFlag(URTX,URT_IT_UG);
    }
    if((URT_ITFlag & URT_IT_RX)==URT_IT_RX)
    {
        data = URT_GetRXData(URTX);
        URT_SetTXData(URTX, 1, data);             
        // To do ......
//        URT_ClearITFlag(URTX,URT_IT_RX);         //read data auto clear RX flag.
    }
    if((URT_ITFlag & URT_IT_TX)==URT_IT_TX)
    {
        // To do ......
        
        URT_ClearITFlag(URTX,URT_IT_TX);          //Write TXData auto clear TX flag.
    }
    if((URT_ITFlag & URT_IT_ERR)==URT_IT_ERR)
    {
        
        if((URT_ITFlag & URT_IT_PE)==URT_IT_PE)
        {
            //To do......
           
            URT_ClearITFlag(URTX,URT_IT_PE);
        }
        if((URT_ITFlag & URT_IT_ROVR)==URT_IT_ROVR)
        {
            //To do......
            
            URT_ClearITFlag(URTX,URT_IT_ROVR);
        }
        if((URT_ITFlag & URT_IT_FE)==URT_IT_FE)
        {
            //To do......
            
            URT_ClearITFlag(URTX,URT_IT_FE);
        }
        
        URT_ClearITFlag(URTX,URT_IT_ERR);          
    }
    if((URT_ITFlag & URT_IT_TC)==URT_IT_TC)
    {
        //To do......
        
        URT_ClearITFlag(URTX, URT_IT_TC);       //Write TXData auto clear TC flag.
    }
}
 
#endif

 
