#include"Usart.h"


void Usart_Init(uint32_t BaudRate)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_Init(GPIOA,&GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = BaudRate;
	USART_InitStructure.USART_HardwareFlowControl =  USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx |USART_Mode_Tx;
	USART_InitStructure.USART_Parity =  USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1,&USART_InitStructure);
	
	
	USART_Cmd(USART1,ENABLE);
	
	USART_ClearFlag(USART1,USART_FLAG_TC);
	(void)USART_ReceiveData(USART1);  
}


void Usart_SendByte(uint8_t SendByte)
{
	while((USART1->SR & USART_SR_TXE) == 0){};
	USART1->DR = SendByte;
}
	
void Usart_SendString(char *Str)
{
	while(*Str)
	{
		Usart_SendByte(*Str++);
	}
}

uint8_t Usart_ReceiveByte()
{
	
	while((USART1->SR & USART_SR_RXNE)==0){};
	return (uint8_t)USART1->DR;
}


// 重定向 fputc 函数
// 当你调用 printf 时，系统最终会通过这个函数把字符一个一个发出去
int fputc(int ch, FILE *f)
{
	while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
	Usart_SendByte((uint8_t)ch); // 调用你写好的发送函数
	return ch;
}














	
	//我要再复习一下基本数据类型的大小。char是一个字节，int是两个字节，long int是4个字节，longlong是8个字节？double是多少个字节？




