


/************************************************
读取AS5047P的角度(SPI1)、此代码也适用AS5147、AS5048
PA4--CS
PA5--SLK
PA6--MISO
PA7--MOSI
=================================================
本程序仅供学习，引用代码请标明出处
使用教程：https://blog.csdn.net/loop222/article/details/120431638
          《SimpleFOC移植STM32（三）—— 角度读取》
创建日期：20210909
作    者：loop222 @郑州
************************************************/
/***************************************************************************/
#define SPI_CS_L  GPIO_ResetBits(GPIOA, GPIO_Pin_4)      //CS_L
#define SPI_CS_H  GPIO_SetBits(GPIOA, GPIO_Pin_4)         //CS_H
/***************************************************************************/
extern void delay_s(u32 i);
/***************************************************************************/
void AS5047P_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	SPI_InitTypeDef  SPI_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1,ENABLE);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;  //PA4--CS--推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	SPI_CS_H;
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;//PA5--CLK,PA6--MISO,PA7--MOSI,
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;//SPI1--双线全双工！！
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_16b;   //16位数据
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;      //CPOL=0
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;    //CPHA=1
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;       //NSS 信号由硬件管理
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_8;  //8--9MHz
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
	SPI_InitStructure.SPI_CRCPolynomial = 7;   //CRC 值计算的多项式
	SPI_Init(SPI1, &SPI_InitStructure);
	SPI_Cmd(SPI1, ENABLE);
}
/***************************************************************************/
uint16_t SPIx_ReadWriteByte(uint16_t byte)
{
	uint16_t retry = 0;
	
	while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET)
	{
		if(++retry>500)return 0;
	}
	SPI_I2S_SendData(SPI1, byte);
	retry = 0;
	while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET) 
	{
		if(++retry>500)return 0;
	}
	return SPI_I2S_ReceiveData(SPI1);
}
/***************************************************************************/
uint16_t ReadRegister(uint16_t addr)
{
	uint16_t back;
	
	SPI_CS_L;
	SPIx_ReadWriteByte(addr);
	SPI_CS_H;
	delay_s(20);  //1us
	
	SPI_CS_L;
	back = SPIx_ReadWriteByte(0);
	SPI_CS_H;
	delay_s(20);  //1us
	
	return back;
}
/***************************************************************************/
void WriteRegister(uint16_t addr,uint16_t data)
{
	SPI_CS_L;
	SPIx_ReadWriteByte(addr);
	SPI_CS_H;
	delay_s(20);  //1us
	
	SPI_CS_L;
	SPIx_ReadWriteByte(data);
	SPI_CS_H;
	delay_s(20);  //1us
}
/***************************************************************************/

