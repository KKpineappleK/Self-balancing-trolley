#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>

void HC05_Init(void);
void HC05_SendByte(uint8_t);
void HC05_SendArray(uint8_t *, uint16_t);
void HC05_SendString(char *);

#endif
