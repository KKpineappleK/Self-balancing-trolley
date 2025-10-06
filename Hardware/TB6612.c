#include "stm32f10x.h"                  // Device header
#include "PWM.h"
//AIN1：PB14
//AIN2：PB15
//BIN1：PB13
//BIN2：PB12

void TB6612_Init(void)
{
	PWM_Init();
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/// @brief 设置轮子速度
/// @param 2：A轮子  1:B轮子
/// @param +100 -- -100的PWM值
/// @return 无
void TB6612_Speed(uint8_t lun, int16_t Value)
{
	if (Value > 1000)	//规范数据大小
	{
		Value = 1000;
	}
	if (Value < -1000)
	{
		Value = -1000;
	}
	
	if (lun == 2)	//A轮
	{
		if (Value >= 0)	//控制转动方向
		{
			GPIO_WriteBit(GPIOB, GPIO_Pin_14, Bit_SET);
			GPIO_WriteBit(GPIOB, GPIO_Pin_15, Bit_RESET);
		}
		else
		{
			Value = -Value;
			GPIO_WriteBit(GPIOB, GPIO_Pin_14, Bit_RESET);
			GPIO_WriteBit(GPIOB, GPIO_Pin_15, Bit_SET);
		}
	}
	else			//B轮
	{
		if (Value >= 0)	//控制转动方向
		{
			GPIO_WriteBit(GPIOB, GPIO_Pin_13, Bit_SET);
			GPIO_WriteBit(GPIOB, GPIO_Pin_12, Bit_RESET);
		}
		else
		{
			Value = -Value;
			GPIO_WriteBit(GPIOB, GPIO_Pin_13, Bit_RESET);
			GPIO_WriteBit(GPIOB, GPIO_Pin_12, Bit_SET);
		}
	}
	
	PWM_SetCCR(lun, Value);	//控制电机速度
}

void TB6612_TwoSpeed(int16_t Value1, int16_t Value2)
{
	TB6612_Speed(1, Value1);
	TB6612_Speed(2, Value2);
}
