#ifndef __TB6612_H
#define __TB6612_H

void TB6612_Init(void);
void TB6612_Speed(uint8_t lun, int16_t Value);
void TB6612_TwoSpeed(int16_t Value1, int16_t Value2);

#endif
