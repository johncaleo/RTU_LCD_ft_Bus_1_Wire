#ifndef __MEASUREMENT_CONTROL_H__
#define __MEASUREMENT_CONTROL_H__

#include "main.h"
#include "MG32x02z__Common_DRV.H"

typedef struct
{
	uint8_t rev;
} measurement_ctx_t;

extern measurement_ctx_t measurement_ctx;

void measurement_control_task(void);
uint8_t measure_return_current_state(void);
void reset_state(void);
#endif
