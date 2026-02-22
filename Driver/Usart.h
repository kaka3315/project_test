#ifndef _USART_H_
#define _USART_H_

#include<stdint.h>
#include"stm32f10x.h"
#include<stdio.h>

void Usart_Init(uint32_t BaudRate);
void Usart_SendByte(uint8_t SendByte);
void Usart_SendString(char *Str);
uint8_t Usart_ReceiveByte(void);

#endif

