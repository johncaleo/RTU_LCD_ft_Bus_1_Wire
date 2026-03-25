#ifndef __IWDT_H
#define __IWDT_H 28082021

#include "main.h"
#include "MG32x02z__Common_DRV.H"

#include "MG32x02z_CSC_MID.h"
#include "MG32x02z_IWDT_MID.h"

void MX_IWDT_Init(void);
void IWDT_reload_counter(void);
void IWDT_Callback(void);

#endif
