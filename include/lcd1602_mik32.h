#ifndef LCD1602_MIK32
#define LCD1602_MIK32

#include "mik32_hal_i2c.h"

#define ADDRESS 0x7C // универсальный ли?

// RS
#define INSTRUCTION_REGISTER 0
#define DATA_REGISTER 1

// RW
#define REGISTER_WRITE 0
#define REGISTER_READ 1



uint8_t address = 0b01111100; // адрес


#endif 