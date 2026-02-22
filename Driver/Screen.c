#include"Screen.h"


void LCD_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 1. 开启时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | 
                           RCC_APB2Periph_GPIOC | RCC_APB2Periph_SPI1, ENABLE); 
    
    // 2. 配置通用推挽输出 (Out_PP): LED(PA3), CS(PB11), RESET(PB1), DC(PC5)
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_Init(GPIOA, &GPIO_InitStructure);       // LED
    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;
    GPIO_Init(GPIOB, &GPIO_InitStructure);      // RESET 和 CS
    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_Init(GPIOC, &GPIO_InitStructure);      // DC
    
    // 3. 配置复用推挽输出 (AF_PP): SCK(PA5), SDI/MOSI(PA7)
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}


//void LCD_SPI_Config(void)
//{
//    SPI_InitTypeDef  SPI_InitStructure;

//    // 1. 配置 SPI1 结构体参数
//    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex; // 全双工模式
//    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;                      // 设置为主机模式
//    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;                  // 8位数据格式
//    SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;                        // 极性：空闲时为高 (Mode 3)
//    SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;                       // 相位：第二个边沿采样
//    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;                          // 软件控制 CS 引脚
//    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_4; // 速度: 72MHz/4 = 18MHz
//    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;                 // 高位在前
//    SPI_InitStructure.SPI_CRCPolynomial = 7;                           // CRC校验（通常不用）

//    // 2. 写入寄存器并使能 SPI1
//    SPI_Init(SPI1, &SPI_InitStructure);
//    SPI_Cmd(SPI1, ENABLE);
//}

void LCD_Init(void)
{
	LCD_GPIO_Init();
	Spi_init();
}



uint8_t SPI1_Read_Write_Byte(uint8_t Data) 
{
	//while(SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_TXE) == RESET);
	while(!(SPI1->SR & SPI_I2S_FLAG_TXE));
	SPI1->DR = Data;
	//while(SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_RXNE) == RESET);
	while(!(SPI1->SR & SPI_I2S_FLAG_RXNE));
	return SPI1->DR;
}	

void SPI_Write_Data(uint8_t data)
{
	GPIO_SetBits(GPIOC,GPIO_Pin_5);//拉低DC，传输数据
	GPIO_ResetBits(GPIOA,GPIO_Pin_11);//拉低CS
	SPI1_Read_Write_Byte(data);
	GPIO_ResetBits(GPIOA,GPIO_Pin_11);//拉高CS
}

void SPI_Write_Cmd(uint8_t cmd)
{
	GPIO_ResetBits(GPIOC,GPIO_Pin_5);//拉低DC，传输指令
	GPIO_ResetBits(GPIOA,GPIO_Pin_11);//拉低CS
	SPI1_Read_Write_Byte(cmd);
	GPIO_ResetBits(GPIOA,GPIO_Pin_11);//拉高CS
}

