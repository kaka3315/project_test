#ifndef _DELAY_H_
#define _DELAY_H_

#include<stdint.h>
#include<stdio.h>
#include"stm32f10x.h"

void Sys_Delay_us(uint32_t time);
void Sys_Delay_ms(uint32_t time);



#endif
