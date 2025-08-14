
#include "stm32f10x.h"
#include "config.h"
#include "sys.h"
#include "usart.h"

#include "timer.c"
#include "as5047p.c"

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
************************************************/
/******************************************************************************/
void delay_s(u32 i)
{
	while(i--);
}
/******************************************************************************/
void GPIO_Config(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOC|RCC_APB2Periph_AFIO, ENABLE);//使能GPIOA,GPIOB,GPIOC,AFIO;
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;        //LED
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  //复用推挽输出	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;  //速度
	GPIO_Init(GPIOC, &GPIO_InitStructure);            //对选中管脚初始化
	GPIO_ResetBits(GPIOC,GPIO_Pin_13);                //上电点亮LED
}
/******************************************************************************/
/******************************************************************************/
int main(void)
{
	u16 a;
	float b;
	
	GPIO_Config();
	uart_init(115200);
	AS5047P_Init();
	delay_s(0x5fffff);
	printf("Initial OK!\r\n");
	TIM2_Init(999,71);  //1ms定时，中断函数中累加计数器
	
	while(1)
	{
		if(time1_cntr>=200)   //0.2s
			{
				time1_cntr=0;
				LED_blink;
			}
			if(time2_cntr>=100)  //速度可以更快，慢点为了观测角度
			{
				time2_cntr=0;
				a=ReadRegister(0xFFFC)&0x0fff;     //AGC=>bit11:MAGL,bit10:MAGH,bit7-0:AGC   0x01AD
				b=((float)(ReadRegister(0xFFFF)&0x3fff)*360)/16384;   //angle
				printf("AGC=%X,Angle=%.2f\r\n",a,b);
			}
	}
}
/******************************************************************************/

