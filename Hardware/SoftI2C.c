#include "stm32f10x.h"                  // Device header
#include "SoftI2C.h"
#include "Delay.h"

#define ADDRESS 0xA0

void SoftI2C_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_SCL | GPIO_Pin_SDA;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_SetBits(GPIOB, GPIO_Pin_SCL | GPIO_Pin_SDA);
}

void SoftI2C_W_SCL(uint8_t Date)	//读SCL
{
	GPIO_WriteBit(GPIOB, GPIO_Pin_SCL, (BitAction)Date);
	Delay_us(5);
}

void SoftI2C_W_SDA(uint8_t Date)	//读SDA
{
	GPIO_WriteBit(GPIOB, GPIO_Pin_SDA, (BitAction)Date);
	Delay_us(5);
}

uint8_t SoftI2C_R_SDA(void)			//写SDA
{
	uint8_t Date = 0x00;
	Date = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_SDA);
	Delay_us(5);
	return Date;
}

void SoftI2C_Start(void)
{
	SoftI2C_W_SDA(1);
	SoftI2C_W_SCL(1);
	SoftI2C_W_SDA(0);
	SoftI2C_W_SCL(0);
}

void SoftI2C_Stop(void)
{
	SoftI2C_W_SDA(0);
	SoftI2C_W_SCL(1);
	SoftI2C_W_SDA(1);
}

void SoftI2C_W_Bit(uint8_t Date)
{
	SoftI2C_W_SDA(Date);
	SoftI2C_W_SCL(1);
	SoftI2C_W_SCL(0);
}

uint8_t SoftI2C_R_Bit(void)
{
	uint8_t Date = 0x00;
	SoftI2C_W_SDA(1);
	SoftI2C_W_SCL(1);
	Date = SoftI2C_R_SDA();
	SoftI2C_W_SCL(0);
	return Date;
}



void SoftI2C_W_Byte(uint8_t Date)
{
	for (int i = 0; i < 8; i++)
	{
		SoftI2C_W_SDA(!!(Date & 0x80 >> i));
		SoftI2C_W_SCL(1);
		SoftI2C_W_SCL(0);
	}
}

uint8_t SoftI2C_R_Byte(void)
{
	uint8_t Date = 0x00;
	SoftI2C_W_SDA(1);
	for (int i = 0; i < 8; i++)
	{
		SoftI2C_W_SCL(1);
		Date |= SoftI2C_R_SDA() << (7 - i);
		SoftI2C_W_SCL(0);
	}
	return Date;
}

void SoftI2C_W_1Data(uint8_t RegAddress, uint8_t Data)		//指定地址写
{
	SoftI2C_Start();
	SoftI2C_W_Byte(ADDRESS | 0x00);
	SoftI2C_R_Bit();
	SoftI2C_W_Byte(RegAddress);
	SoftI2C_R_Bit();
	SoftI2C_W_Byte(Data);
	SoftI2C_R_Bit();
	SoftI2C_Stop();
}

uint8_t SoftI2C_R_1Data(uint8_t RegAddress)					//指定地址读
{
	uint8_t Data;
	
	SoftI2C_Start();
	SoftI2C_W_Byte(ADDRESS | 0x00);
	SoftI2C_R_Bit();
	SoftI2C_W_Byte(RegAddress);
	SoftI2C_R_Bit();
	
	SoftI2C_Start();
	SoftI2C_W_Byte(RegAddress | 0x01);
	SoftI2C_R_Bit();
	Data = SoftI2C_R_Byte();
	SoftI2C_W_Bit(1);
	SoftI2C_Stop();
	
	return Data;
}

void SoftI2C_W_2Data(uint8_t RegAddress, uint16_t Data)	//指定地址写两位
{
	uint8_t DataL, DataH;
	DataL = (uint8_t)Data;
	DataH = (uint8_t)(Data >> 8);
	
	SoftI2C_Start();
	SoftI2C_W_Byte(ADDRESS);
	SoftI2C_R_Bit();
	SoftI2C_W_Byte(RegAddress);
	SoftI2C_R_Bit();
	SoftI2C_W_Byte(DataL);
	SoftI2C_R_Bit();
	SoftI2C_W_Byte(DataH);
	SoftI2C_R_Bit();
	SoftI2C_Stop();
}

int16_t SoftI2C_R_2Data(uint8_t RegAddress)			//指定地址读两位
{
	uint8_t DataL, DataH;
	
	SoftI2C_Start();
	SoftI2C_W_Byte(ADDRESS);
	SoftI2C_R_Bit();
	SoftI2C_W_Byte(RegAddress);
	SoftI2C_R_Bit();
	
	SoftI2C_Start();
	SoftI2C_W_Byte(ADDRESS | 0x01);
	SoftI2C_R_Bit();
	DataL = SoftI2C_R_Byte();
	SoftI2C_W_Bit(0);
	DataH = SoftI2C_R_Byte();
	SoftI2C_W_Bit(1);
	SoftI2C_Stop();
	
	return (int16_t)(DataL | (DataH << 8));
}

uint8_t Soft_Write(uint8_t address)
{
	uint8_t bit;
	
	SoftI2C_Start();
	SoftI2C_W_Byte(address);
	bit = SoftI2C_R_Bit();
	SoftI2C_W_Byte(0x00);				//发送寄存器地址
	SoftI2C_R_Bit();					//接收应答
	SoftI2C_W_Byte(0x00);				//发送要写入寄存器的数据
	SoftI2C_R_Bit();					//接收应答
	SoftI2C_Stop();						//I2C终止
	
	return bit;
}


