#ifndef MATRIX7219_H
#define MATRIX7219_H

#include "mik32_hal_spi.h"
#include "uart_lib.h"
#include "xprintf.h"
#include <stdlib.h>

#define DECODING_ADDRESS 0x09
#define INTENSITY_ADDRESS 0x0A
#define SCAN_LIMIT_ADDRESS 0x0B
#define MODE_ADDRESS 0x0C
#define DISPLAY_TEST_ADDRESS 0x0F

#define NO_DECODE 0
#define DECODE_FOR_0 1
#define DECODE_FOR_3_0 0x0F
#define DECODE_FOR_7_0 0xFF

#define SHUTDOWN_MODE 0
#define NORMAL_OPERATION 1

#define SCAN_0 0x00
#define SCAN_01 0x01
#define SCAN_02 0x02
#define SCAN_03 0x03
#define SCAN_04 0x04
#define SCAN_05 0x05
#define SCAN_06 0x06
#define SCAN_07 0x07

#define FRAME_SIZE 8

#define NO_TEST 0
#define TEST 1

typedef struct __matrix7219_DisplayHandleTypeDef{

    SPI_HandleTypeDef* hspi;
    uint8_t frame[FRAME_SIZE];

} matrix7219_DisplayHandleTypeDef;

void matrix7219_DisplayWrite(matrix7219_DisplayHandleTypeDef* matrix, uint8_t address, uint8_t data); // осуществляет передачу данных на дисплей в виде массива из двух 8-битных чисел
void matrix7219_DisplayInit(matrix7219_DisplayHandleTypeDef* matrix, uint8_t decoding, uint8_t intensity, uint8_t scan, uint8_t operation, uint8_t test, SPI_HandleTypeDef* hspi); // display initialisation
void matrix7219_DisplayWriteFull(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing); // sending an array that represents a drawing to the display
void matrix7219_DisplayClear(matrix7219_DisplayHandleTypeDef* matrix); 
void matrix7219_AnimationSlide(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing, uint16_t delay); // drawing -> blank str -> drawing 
void matrix7219_AnimationInvert(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing, uint16_t delay);
void matrix7219_AnimationShift(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing, uint16_t delay);
void matrix7219_DisplayReset(matrix7219_DisplayHandleTypeDef* matrix); // sets shutdown mode and then swithces to normal operation
void matrix7219_DisplayDrawDot(matrix7219_DisplayHandleTypeDef* matrix, uint8_t row, uint8_t column); // ~b
void matrix7219_DisplaySaveFrame(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing); 

#endif
