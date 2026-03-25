


/**
 ******************************************************************************
 *
 * @file        MG32x02z_USB_IRQ.c
 * @brief       The demo USB IRQ C file.
 *
 * @par         Project
 *              MG32x02z
 * @version     V1.00
 * @date        2021/01/21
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


#include "MG32x02z__Common_DRV.h"
#include "MG32x02z_USB_DRV.h"


#if defined USB_Base

/**
 *******************************************************************************
 * @brief	    USB interrupt function.
 * @details     
 * @return      
 * @exception   No
 * @note
 * @par         Example
 * @code
 * @endcode
 *******************************************************************************
 */
__weak void USB_IRQHandler(void)
{
    uint32_t   USBIRQ_Status;
    uint32_t   USBEPIRQ_Status;
    uint8_t    USB_LPM_BLE;
    
    USBIRQ_Status = USB_GetITAllFlagStatus() & USB_GetITIEAllStatus();
    
    //====================================================================
    //Bus Event Relationship Flag
    if( (USBIRQ_Status & USB_IT_BUS)!=0)
    {
        //---------------------------------------------------------------------
        //Detect Bus Suspend 
        if(( USBIRQ_Status & USB_IT_BUS_SUSF)==USB_IT_BUS_SUSF)
        {
            USB_ClearITFlag( USB_IT_BUS_SUSF | USB_IT_BUS);
            
            // To do ......
            
        }
        else
        {
            //---------------------------------------------------------------------
            //Detect Bus Reset.
            if((USBIRQ_Status & USB_IT_BUS_RSTF) == USB_IT_BUS_RSTF)
            {
                USB_ClearITFlag(USB_IT_BUS_RSTF);
                
                //To do ......
            }
            //-----------------------------------------------------------------
            //Detect Bus Resume
            else if((USBIRQ_Status & USB_IT_BUS_RSMF)==USB_IT_BUS_RSMF)
            {
                USB_ClearITFlag(USB_IT_BUS_RSMF);
                
                //To do ......
            }
            //-----------------------------------------------------------------
            //Device wakeup by bus reset.
            else if((USBIRQ_Status & USB_IT_BUS_RWKF)==USB_IT_BUS_RWKF)
            {
                USB_ClearITFlag(USB_IT_BUS_RWKF);
                
                //To do ......
            }
        }
    }
    //=====================================================================
    //LPM ACK flag.
    else if( USBIRQ_Status & USB_IT_LPM)
    {
        if( USB_GetLPMbRemoteWake()!=0)
        {
            //-----------------------------------------------------
            // LPM allow remote wakeup
            
            //To do ......
        }
        else
        {
            //------------------------------------------------------
            // LPM no allow remote wakeup
            
            //To do ......
        }
        
        USB_ClearITFlag( USB_IT_LPM);
    }
    //=====================================================================
    //SOF flag
    else if( USBIRQ_Status & USB_IT_SOF)
    {
        USB_ClearITFlag( USB_IT_SOF);
        
        
        //To do......
    }
    //=======================================================================
    //Endpoint Relationship flag
    else
    {
        //--------------------------------------------------------
        //Endpoint 0 control
        if((USBIRQ_Status & USB_IT_EP1) == USB_IT_EP1)
        {
            USBEPIRQ_Status = USB_GetEndpointITFlagStatus(USB_EP0);
            
            //-----------------------------------------------------
            // Transmission done flag.
            if((USBEPIRQ_Status & USB_EP_ITFLAG_TXDONE)==USB_EP_ITFLAG_TXDONE)
            {
                USB_ClearEndpointFlag( USB_EP0 , USB_EP_FLAG_TXDONE);

                // To do ......
            }
            //-----------------------------------------------------
            // Receiving done flag.
            else if((USBEPIRQ_Status & USB_EP_ITFLAG_RXDONE)==USB_EP_ITFLAG_RXDONE)
            {
                USB_ClearEndpointFlag( USB_EP0 , USB_EP_FLAG_RXDONE);

                // To do ......
            }
            //-----------------------------------
            // Transmission NAK flag
            else if((USBEPIRQ_Status & USB_EP_ITFLAG_TXNAK)==USB_EP_ITFLAG_TXNAK)
            {
                USB_ClearEndpointFlag( USB_EP0 , USB_EP_FLAG_TXNAK);
                
                // To do ......
            }
            //-----------------------------------
            // Reciving NAK flag
            else if((USBEPIRQ_Status & USB_EP_ITFLAG_RXNAK)==USB_EP_ITFLAG_RXNAK)
            {
                USB_ClearEndpointFlag( USB_EP0 , USB_EP_FLAG_RXNAK);
                
                //To do ......
            }
            //-----------------------------------
            // Transmission STALL flag
            else if((USBEPIRQ_Status & USB_EP_ITFLAG_TXSTALL)==USB_EP_ITFLAG_TXSTALL)
            {
                USB_ClearEndpointFlag( USB_EP0 , USB_EP_FLAG_TXSTALL);
                
                //To do ......
            }
            else if((USBEPIRQ_Status & USB_EP_ITFLAG_RXSTALL)==USB_EP_ITFLAG_RXSTALL)
            {
                USB_ClearEndpointFlag( USB_EP0 , USB_EP_FLAG_RXSTALL);
                
                //To do ......
            }
        }
        //----------------------------------------------------------
        //Endpoint 1 (If Endpoint is RX double buffer)
        if((USBIRQ_Status & USB_IT_EP1) == USB_IT_EP1)
        {
            USBEPIRQ_Status = USB_GetEndpointITFlagStatus(USB_EP1);
            
            //-----------------------------------------------------
            // RX Buffr0 receiving done flag.
            if((USBEPIRQ_Status & USB_EP_ITFLAG_DBUFFER0_RXDNE)==USB_EP_ITFLAG_DBUFFER0_RXDNE)
            {
                USB_ClearEndpointFlag( USB_EP1 , USB_EP_FLAG_DBUFFER0_RXDONE);

                // To do ......
            }
            //-----------------------------------------------------
            // RX Buffer1 receiving done flag.
            else if((USBEPIRQ_Status & USB_EP_ITFLAG_DBUFFER1_TXDNE)==USB_EP_ITFLAG_DBUFFER1_TXDNE)
            {
                USB_ClearEndpointFlag( USB_EP1 , USB_EP_FLAG_DBUFFER1_RXDONE);

                // To do ......
            }
        }
        //----------------------------------------------------------
        //Endpoint 2 (If Endpoint is TX double buffer)
        if((USBIRQ_Status & USB_IT_EP2) == USB_IT_EP2)
        {
            USBEPIRQ_Status = USB_GetEndpointITFlagStatus(USB_EP2);
            
            //-----------------------------------------------------
            // TX Buffer0 transmission done.
            if((USBEPIRQ_Status & USB_EP_ITFLAG_DBUFFER0_TXDONE)==USB_EP_ITFLAG_DBUFFER0_TXDONE)
            {
                USB_ClearEndpointFlag( USB_EP2 , USB_EP_FLAG_DBUFFER0_TXDONE);

                // To do ......
            }
            //-----------------------------------------------------
            // RX Buffer1 transmission done.
            else if((USBEPIRQ_Status & USB_EP_ITFLAG_DBUFFER1_TXDONE)==USB_EP_ITFLAG_DBUFFER1_TXDONE)
            {
                USB_ClearEndpointFlag( USB_EP2 , USB_EP_FLAG_DBUFFER1_TXDONE);

                // To do ......
            }
        }
        //===========================================================
        //USB_EP3 ~ USB_EP7 refer to USB_EP1 ~ USB_EP2
        
        
    }
    
}


#endif








