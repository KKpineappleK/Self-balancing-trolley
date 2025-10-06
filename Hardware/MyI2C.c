#include "stm32f10x.h"                  // Device header
//PB10 -> I2C2_SCL
//PB11 -> I2C2_SDA
//PB6 -> I2C1_SCL
//PB7 -> I2C1_SDA
//复用I2C1:
//PB8 -> I2C1_SCL
//PB9 -> I2C1_SDA

#define ADDRESS 0x50

void MyI2C_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	//RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	
	//GPIO_PinRemapConfig(GPIO_Remap_I2C1, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	I2C_InitTypeDef I2C_InitStructure;
	I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;			//使能应答
	I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;	//使用7位地址
	I2C_InitStructure.I2C_ClockSpeed = 50000;			//时钟频率50kHz
	I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;	//高低电平时间比1:1
	I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;			//I2C模式
	I2C_InitStructure.I2C_OwnAddress1 = 0x00;				//从模式地址为0
	I2C_Init(I2C1, &I2C_InitStructure);
	
	I2C_Cmd(I2C1, ENABLE);
}

void MyI2C_WaitEvent(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT)
{
	uint32_t i = 10000;
	while (I2C_CheckEvent(I2Cx, I2C_EVENT) != SUCCESS)
	{
		i--;
		if (i == 0)
		{
			break;
		}
	}
}

void MyI2C_Write_1Byte(uint8_t RegAddress, uint8_t Data)
{
	I2C_GenerateSTART(I2C1, ENABLE);		//起始
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT);
	
	I2C_Send7bitAddress(I2C1, ADDRESS, I2C_Direction_Transmitter);		//从机地址+读
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED);
	
	I2C_SendData(I2C1, RegAddress);			//发送寄存器地址
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTING);
	
	I2C_SendData(I2C1, Data);				//发送数据
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED);
	
	I2C_GenerateSTOP(I2C1, ENABLE);			//终止
}

void MyI2C_Write_2Byte(uint8_t RegAddress, uint16_t Data)
{
	uint8_t DataL, DataH;
	DataL = (uint8_t)Data;
	DataH = (uint8_t)(Data >> 8);
	
	I2C_GenerateSTART(I2C1, ENABLE);		//起始
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT);
	
	I2C_Send7bitAddress(I2C1, ADDRESS, I2C_Direction_Transmitter);		//从机地址+读
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED);
	
	I2C_SendData(I2C1, RegAddress);			//发送寄存器地址
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTING);
	
	I2C_SendData(I2C1, DataL);				//发送数据低位
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTING);
	
	I2C_SendData(I2C1, DataH);				//发送数据高位
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED);
	
	I2C_GenerateSTOP(I2C1, ENABLE);			//终止
}


uint8_t MyI2C_Read_1Byte(uint8_t RegAddress)
{
	uint8_t Data;
	
	I2C_GenerateSTART(I2C1, ENABLE);		//起始
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT);
	
	I2C_Send7bitAddress(I2C1, ADDRESS, I2C_Direction_Transmitter);		//发从机地址+写
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED);
	
	I2C_SendData(I2C1, RegAddress);			//发寄存器地址
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED);
	
	I2C_GenerateSTART(I2C1, ENABLE);		//起始
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT);
	
	I2C_Send7bitAddress(I2C1, ADDRESS, I2C_Direction_Receiver);		//发从机地址+读
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED);
	
	I2C_AcknowledgeConfig(I2C1, DISABLE);	//最后一位前，应答失能，产生终止
	I2C_GenerateSTOP(I2C1, ENABLE);	
	
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED);			//读取数据
	Data = I2C_ReceiveData(I2C1);
	
	I2C_AcknowledgeConfig(I2C1, ENABLE);	//应答使能
	
	return Data;
}

uint16_t MyI2C_Read_2Byte(uint8_t RegAddress)
{
	uint8_t DataL, DataH;
	
	/* 发送起始信号 */
	I2C_GenerateSTART(I2C1, ENABLE);
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT);
	
	/* 发送 JY901 设备地址（写模式） */
	I2C_Send7bitAddress(I2C1, ADDRESS, I2C_Direction_Transmitter);
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED);
	
	/* 发送要读取的寄存器地址 */
	I2C_SendData(I2C1, RegAddress);
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED);
	
	/* 发送重复起始信号 */
	I2C_GenerateSTART(I2C1, ENABLE);
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT);
	
	/* 发送 JY901 设备地址（读模式） */
	I2C_Send7bitAddress(I2C1, ADDRESS, I2C_Direction_Receiver);
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED);
	
	/* 读取 2 字节数据（低位在前） */
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED);
	DataL = I2C_ReceiveData(I2C1);
	
	/* 最后 1 字节发送 NACK */
	I2C_AcknowledgeConfig(I2C1, DISABLE);	//最后一位前，应答失能，产生终止
	I2C_GenerateSTOP(I2C1, ENABLE);	
	
	MyI2C_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED);			//读取数据高位
	DataH = I2C_ReceiveData(I2C1);
	
	I2C_AcknowledgeConfig(I2C1, ENABLE);	//应答使能
	
	return (uint16_t)(DataL | (DataH << 8));
}
