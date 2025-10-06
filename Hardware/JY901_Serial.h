#ifndef __JY901_SERIAL_H
#define __JY901_SERIAL_H

void JY901_Init(void);
void JY901_R(uint8_t Type, uint8_t outData[8]);
void JY901_R_Palstance(int8_t outData[3]);
void JY901_R_Angle(int8_t outData[3]);

#endif
