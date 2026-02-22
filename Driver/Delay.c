#include"Delay.h"

volatile uint32_t Systick_ticks = 0;
//void Systick_Init(void)
//{
//	SysTick_Config(SystemCoreClock/1000000);
//}


//上限233ms,因为load是24位寄存器
void Sys_Delay_us(uint32_t time)
{	
	SysTick->LOAD = time*72;
	SysTick->CTRL |= SysTick_CTRL_CLKSOURCE_Msk;
	SysTick->VAL = 0;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	while(!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));
	SysTick->CTRL &=~ SysTick_CTRL_ENABLE_Msk;
}

void Sys_Delay_ms(uint32_t time)
{	
	while(time--)
	{
		Sys_Delay_us(1000);
	}
}


