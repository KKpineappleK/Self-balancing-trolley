#ifndef __MYI2C_H
#define __MYI2C_H

void MyI2C_Init(void);

void MyI2C_Write_1Byte(uint8_t RegAddress, uint8_t Data);
void MyI2C_Write_2Byte(uint8_t RegAddress, uint16_t Data);

uint8_t MyI2C_Read_1Byte(uint8_t RegAddress);
uint16_t MyI2C_Read_2Byte(uint8_t RegAddress);


#endif
