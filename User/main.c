#include<stdint.h>
#include<stdio.h>
#include"stm32f10x.h"
#include"Usart.h"
#include"Screen.h"
int  main(void)
{
	Usart_Init(115200);
	printf("串口初始化\r\n");
	LCD_Init();
	printf("LCD初始化\r\n");
	LCD_LED_ON;
	while(1)
	{	
	}
}

