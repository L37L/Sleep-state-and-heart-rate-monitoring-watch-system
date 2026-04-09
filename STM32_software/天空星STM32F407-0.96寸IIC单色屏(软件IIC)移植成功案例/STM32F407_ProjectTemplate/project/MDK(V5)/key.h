#ifndef __KEY_H
#define __KEY_H 

#include "board.h"
#include "stm32f4xx.h"
#include <stdio.h>

void LED_init(void);
void key_init(void);
uint8_t key_scan(void);
void power_pin_init(void);
void shut_down(void);
#endif
