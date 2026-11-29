/*
 * dht20.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdio.h>
#include "main.h"
#include "i2c-lcd.h"

//#include "software_timer.h"


extern uint16_t value_x10[2];
extern char temp[20],humid[20];

void dht20_init(void);

void dht20_reset(uint8_t);

void dht20_read(uint16_t*);

void dht20_start(void);

void init_reading(void);

//void reading_fsm_run(void);

#endif /* INC_DHT20_H_ */
