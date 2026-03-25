/** @file:    saturation.c
 *  @details: Value limitation
 *
 *  @author: ThanhNK 
 *  @note:   No Note at the moment
 *  @bug:    No known bugs.
 *
 *  MODIFICATION HISTORY:
 *
 *  Ver   Who       Date                Changes
 *  ----- --------- ------------------  ----------------------------------------
 *  0.00  ThanhNK   Sep 04, 2020        Create new
 *
 *
 * THE SOURCE CODE AND ITS RELATED DOCUMENTATION IS PROVIDED "AS IS". A&T VIETNAM
 * JSC MAKES NO OTHER WARRANTY OF ANY KIND, WHETHER EXPRESS, IMPLIED OR,
 * STATUTORY AND DISCLAIMS ANY AND ALL IMPLIED WARRANTIES OF MERCHANTABILITY,
 * SATISFACTORY QUALITY, NON INFRINGEMENT AND FITNESS FOR A PARTICULAR PURPOSE.
 *
 * THE SOURCE CODE AND DOCUMENTATION MAY INCLUDE ERRORS. A&T VIETNAM JSC
 * RESERVES THE RIGHT TO INCORPORATE MODIFICATIONS TO THE SOURCE CODE IN LATER
 * REVISIONS OF IT, AND TO MAKE IMPROVEMENTS OR CHANGES IN THE DOCUMENTATION OR
 * THE PRODUCTS OR TECHNOLOGIES DESCRIBED THEREIN AT ANY TIME.
 *
 * A&T VIETNAM JSC SHALL NOT BE LIABLE FOR ANY DIRECT, INDIRECT OR
 * CONSEQUENTIAL DAMAGE OR LIABILITY ARISING FROM YOUR USE OF THE SOURCE CODE OR
 * ANY DOCUMENTATION, INCLUDING BUT NOT LIMITED TO, LOST REVENUES, DATA OR
 * PROFITS, DAMAGES OF ANY SPECIAL, INCIDENTAL OR CONSEQUENTIAL NATURE, PUNITIVE
 * DAMAGES, LOSS OF PROPERTY OR LOSS OF PROFITS ARISING OUT OF OR IN CONNECTION
 * WITH THIS AGREEMENT, OR BEING UNUSABLE, EVEN IF ADVISED OF THE POSSIBILITY OR
 * PROBABILITY OF SUCH DAMAGES AND WHETHER A CLAIM FOR SUCH DAMAGE IS BASED UPON
 * WARRANTY, CONTRACT, TORT, NEGLIGENCE OR OTHERWISE.
 *
 * (C)Copyright A&T VIETNAM JSC 2020 All rights reserved
 ******************************************************************************/

/***************************** Include Files *********************************/
#include "saturation.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/********************** Internal Function Prototypes *************************/

/************************** Variable Definitions *****************************/

/********************* Exported Function Definitions *************************/
/**
 * @brief      Value limitation
 *
 * @param[in]  value      The value
 * @param[in]  min_value  The minimum value
 * @param[in]  max_value  The maximum value
 *
 * @return     The limited value
 */
int32_t saturation(int32_t value,
                   int32_t min_value,
                   int32_t max_value)
{

   int32_t ret = 0;

   if (value > max_value)
    {
       ret = max_value;
    }
   else if (value < min_value)
    {
       ret = min_value;
    }
   else
    {
       ret = value;
    }

   return(ret);
}
/********************* Internal Function Definitions *************************/

/*****************************************************************************/
