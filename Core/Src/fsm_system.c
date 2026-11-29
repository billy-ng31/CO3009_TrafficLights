/*
 * fsm_system.c
 *
 *  Created on: 19 Nov 2026
 *      Author: Admin
 */

#include "fsm_system.h"
#include "button.h"
#include "software_timer.h"

void fsm_system_run(void) {
	switch (system_mode) {
	        case MODE_AUTO:       fsm_auto_run();       break;
	        case MODE_MANUAL:     fsm_manual_run();     break;
	        case MODE_TUNING:     fsm_tuning_run();     break;
	        case MODE_YEL_BLINK:  fsm_blink_run();      break;
	        default: break;
	    }

}
