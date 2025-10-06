#ifndef __SOFTI2C_H
#define __SOFTI2C_H

#define GPIO_Pin_SCL GPIO_Pin_8
#define GPIO_Pin_SDA GPIO_Pin_9

void SoftI2C_Init(void);			//初始化gpio接口

void SoftI2C_W_SCL(uint8_t Date);	//读SCL
void SoftI2C_W_SDA(uint8_t Date);	//读SDA
uint8_t SoftI2C_R_SDA(void);		//写SDA

void SoftI2C_Start(void);			//起始
void SoftI2C_Stop(void);			//中止
void SoftI2C_W_Bit(uint8_t Date);	//发送一位
uint8_t SoftI2C_R_Bit(void);		//接收一位
void SoftI2C_W_Byte(uint8_t Date);	//发送一字节
uint8_t SoftI2C_R_Byte(void);		//接收一字节

void SoftI2C_W_1Data(uint8_t RegAddress, uint8_t Data);	//指定地址写
void SoftI2C_W_2Data(uint8_t RegAddress, uint16_t Data);//指定地址写两位

uint8_t SoftI2C_R_1Data(uint8_t RegAddress);			//指定地址读
int16_t SoftI2C_R_2Data(uint8_t RegAddress);			//指定地址读两位

uint8_t Soft_Write(uint8_t address);


#endif
