#ifndef __JY901_I2C_H
#define __JY901_I2C_H

void JY901_Init(void);
void JY901_R_Angle(int16_t outData[3]);
void JY901_R_Palstance(int16_t outData[3]);

#endif
