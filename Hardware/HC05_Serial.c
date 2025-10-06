#include "stm32f10x.h"                  // Device header
#include "TB6612.h"
#include <stdio.h>
#include <string.h>
//PB10->USART3.TX  PB11->USART3.RX

float Stand_P, Stand_I, Stand_D;
float Speed_P, Speed_I, Speed_D;
float Turn_P;
int32_t aim_Speed, aim_Palstance;

void HC05_Init(void)
{
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 9600;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Tx |  USART_Mode_Rx;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART3, &USART_InitStructure);
	
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	USART_Cmd(USART3, ENABLE);
	
	Stand_P = 41.45;
	Stand_I = 5.69;
	Stand_D = 2.47;
	
	Speed_P = 3.2;
	Speed_I = 0.293;
	Speed_D = 0.61;
	
	Turn_P = 0.868;
	
	aim_Speed = 0;
	aim_Palstance = 0;
}


void HC05_SendByte(uint8_t Byte)
{
	while(USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
	USART_SendData(USART3, Byte);
}

void HC05_SendArray(uint8_t num[], uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i++)
		HC05_SendByte(num[i]);
}

void HC05_SendString(char *String)
{
	uint16_t i = 0;
	
	while(String[i] != '\0')
		HC05_SendByte(String[i++]);
}

void USART3_IRQHandler(void)
{
	static uint8_t HCO5_RxData[39];
	static uint8_t State = 0;
	if (USART_GetFlagStatus(USART3, USART_FLAG_RXNE) == SET)
	{
		USART_ClearFlag(USART3, USART_FLAG_RXNE);
		
		HCO5_RxData[State] = USART_ReceiveData(USART3);
		
		if (HCO5_RxData[State] == 0x5A)
		{
			
			float a;
			memcpy(&a, &HCO5_RxData[9], sizeof(float));
			if (State == 38)
			{
				memcpy(&aim_Speed, &HCO5_RxData[1], sizeof(int32_t));
				memcpy(&aim_Palstance, &HCO5_RxData[5], sizeof(int32_t));
				if (a)
				{
					memcpy(&Stand_P, &HCO5_RxData[9], sizeof(float));
					memcpy(&Stand_I, &HCO5_RxData[13], sizeof(float));
					memcpy(&Stand_D, &HCO5_RxData[17], sizeof(float));
					memcpy(&Speed_P, &HCO5_RxData[21], sizeof(float));
					memcpy(&Speed_I, &HCO5_RxData[25], sizeof(float));
					memcpy(&Turn_P, &HCO5_RxData[29], sizeof(float));
					memcpy(&Speed_D, &HCO5_RxData[33], sizeof(float));
				}
			}
			State = 0;
		}
		else
		{
			State++;
		}
	}
}

///重定向c库函数printf到串口，重定向后可使用printf函数
int fputc(int ch, FILE *f)
{
		HC05_SendByte(ch);	
	
		return (ch);
}
 
///重定向c库函数scanf到串口，重写向后可使用scanf、getchar等函数
//int fgetc(FILE *f)
//{
//		/* 等待串口输入数据 */
//		while (USART_GetFlagStatus(USART3, USART_FLAG_RXNE) == RESET);
// 
//		return (int)USART_ReceiveData(USART3);
//}

