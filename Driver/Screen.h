#ifndef _SCREEN_H_
#define _SCREEN_H_


#include<stdint.h>
#include<stdio.h>
#include"stm32f10x.h"
#include"Spi.h"

void LCD_GPIO_Init(void);
void LCD_Init(void);


#define	LCD_LED_ON 	 GPIO_SetBits(GPIOA, GPIO_Pin_3)
#define LCD_LED_OFF  GPIO_ResetBits(GPIOA, GPIO_Pin_3)



#endif
