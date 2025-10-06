#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>

void Serial_Init(void);
void Serial_SendByte(uint8_t);
void Serial_SendArral(uint8_t *, uint16_t);
void Serial_SendString(char *);

#endif
