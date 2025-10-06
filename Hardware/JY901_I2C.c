#include "stm32f10x.h"                  // Device header
#include "JY901_I2C_reg.h"
#include "SoftI2C.h"

void JY901_Init(void)
{
	SoftI2C_Init();
}

void JY901_R_Angle(int16_t outData[3])
{
	outData[0] = (int16_t)SoftI2C_R_2Data(JY_RX);
	outData[1] = (int16_t)SoftI2C_R_2Data(JY_RY);
	outData[2] = (int16_t)SoftI2C_R_2Data(JY_RZ);
	outData[0] = (int16_t)(outData[0] / 32768.0 * 180);
	outData[1] = (int16_t)(outData[1] / 32768.0 * 180);
	outData[2] = (int16_t)(outData[2] / 32768.0 * 180);
}

void JY901_R_Palstance(int16_t outData[3])
{
	outData[0] = (int16_t)SoftI2C_R_2Data(JY_GX);
	outData[1] = (int16_t)SoftI2C_R_2Data(JY_GY);
	outData[2] = (int16_t)SoftI2C_R_2Data(JY_GZ);
	outData[0] = (int16_t)(outData[0] / 32768.0 * 2000);
	outData[1] = (int16_t)(outData[1] / 32768.0 * 2000);
	outData[2] = (int16_t)(outData[2] / 32768.0 * 2000);
}

