#include "stm32f10x.h"                  // Device header
#include "Serial.h"
uint8_t State, d1, d2;
//State	0：要读第一位数据  1：要读第二位数据  2：正在写入数据
//d1	0：读时间  1：读加速度
//d2	x：正在读第x位数
uint8_t Data[12][8];
//		时间	加速度	角速度	角度	.......

void JY901_Init(void)
{
	Serial_Init();
}

void JY901_R(uint8_t Type, uint8_t outData[8])
{
	Type -= 0x50;
	for (int i = 0; i < 8; i++)
	{
		outData[i] = Data[Type][i];
	}
}

void JY901_R_Palstance(int8_t outData[3])
{
	int i;
	short adata;
	for (i = 0; i < 3; i++)
	{
		adata = (short)((short)Data[2][1+2*i]<<8|Data[2][0+2*i]);	//合并高低位
		outData[i] = (int8_t)(adata / 32768.0 * 2000);				//转换数据
	}
}

void JY901_R_Angle(int8_t outData[3])
{
	int i;
	short adata;
	for (i = 0; i < 3; i++)
	{
		adata = (short)((short)Data[3][1+2*i]<<8|Data[3][0+2*i]);	//合并高低位
		outData[i] = (int8_t)(adata / 32768.0 * 180);				//转换数据
	}
}

void USART1_IRQHandler(void)
{
	if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == SET)
	{
		uint8_t RxData;
		
		RxData = USART_ReceiveData(USART1);
		if (State == 0 && RxData == 0x55)	//读取到数据头
		{
			State = 1;
		}
		else if (State == 1)				//判断数据种类
		{
			if (RxData >= 0x50 && RxData <= 0x5A)
			{
				State = 2;
				d1 = RxData - 0x50;
				d2 = 0;
			}
			else
			{
				State = 0;
			}
		}
		else if (State == 2)	//正在读数据
		{
			if (d2 < 8)
			{
				Data[d1][d2++] = RxData;
			}
			else
			{
				State = 0;
			}
		}
		//Serial_SendByte(State);
		
		USART_ClearFlag(USART1, USART_FLAG_RXNE);
	}
}
