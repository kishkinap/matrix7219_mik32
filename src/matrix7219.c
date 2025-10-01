#include "matrix7219.h"

void matrix7219_DisplayWrite(matrix7219_DisplayHandleTypeDef* matrix, uint8_t address, uint8_t data)
{
    xprintf("Start of DisplayWrite\n");
    if (matrix->hspi->Init.ManualCS == SPI_MANUALCS_ON)
    {
        __HAL_SPI_ENABLE(matrix->hspi);
        HAL_SPI_CS_Enable(matrix->hspi, SPI_CS_0);
    }

    uint8_t input[2];
    uint8_t write[] = {address, data};
    HAL_StatusTypeDef SPI_Status = HAL_SPI_Exchange(matrix->hspi, write, input, 2, SPI_TIMEOUT_DEFAULT);

    if (matrix->hspi->Init.ManualCS == SPI_MANUALCS_ON)
    {
        HAL_SPI_CS_Disable(matrix->hspi);
        __HAL_SPI_DISABLE(matrix->hspi);
    }

    if (SPI_Status != HAL_OK)
    {
        xprintf("SPI_Error %d, OVR %d, MODF %d\n", SPI_Status, (*(matrix->hspi)).ErrorCode & HAL_SPI_ERROR_OVR, (*(matrix->hspi)).ErrorCode & HAL_SPI_ERROR_MODF);
        HAL_SPI_ClearError(matrix->hspi);
    }

}

void matrix7219_DisplayInit(matrix7219_DisplayHandleTypeDef* matrix, uint8_t decoding, uint8_t intensity, uint8_t scan, uint8_t operation, uint8_t test, SPI_HandleTypeDef* hspi)
{
    matrix->hspi = hspi;
    for (int i = 0; i < 8; i++)
    {
        matrix->frame[i] = 0;
    }
    matrix7219_DisplayWrite(matrix, DECODING_ADDRESS, decoding);
    matrix7219_DisplayWrite(matrix, INTENSITY_ADDRESS, intensity);
    matrix7219_DisplayWrite(matrix, SCAN_LIMIT_ADDRESS, scan);
    matrix7219_DisplayWrite(matrix, MODE_ADDRESS, operation);
    matrix7219_DisplayWrite(matrix, DISPLAY_TEST_ADDRESS, test);
}

void matrix7219_DisplayClear(matrix7219_DisplayHandleTypeDef* matrix)
{
    for (int i = 1; i <= 8; i++)
    {
        matrix7219_DisplayWrite(matrix, i, 0x00);
        matrix->frame[i-1] = 0x00;
    }
}

void matrix7219_DisplayWriteFull(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing)
{
    for (int i = 1; i<=8; i++)
    {
        matrix7219_DisplayWrite(matrix, i, drawing[i-1]);
    }
}

void matrix7219_DisplayReset(matrix7219_DisplayHandleTypeDef* matrix)
{
    matrix7219_DisplayWrite(matrix, MODE_ADDRESS, SHUTDOWN_MODE);
    HAL_DelayMs(10);
    matrix7219_DisplayWrite(matrix, MODE_ADDRESS, NORMAL_OPERATION);
    HAL_DelayMs(10);
}

void matrix7219_AnimationSlide(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing, uint16_t delay)
{
    for(int i = 1; i <= 3; i++)
    {
        matrix7219_DisplayWrite(matrix, i, 0x00);
        HAL_DelayMs(delay);
    }
    for (int i = 4; i <= 11; i++)
    {
        if (i<=8)
        {
            matrix7219_DisplayWrite(matrix, i, 0x00);
        }
        HAL_DelayMs(delay);
        matrix7219_DisplayWrite(matrix, i-3, drawing[i-4]);
    }
}

void matrix7219_AnimationInvert(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing, uint16_t delay)
{
    uint8_t buf[8];
    for (int i = 0; i < 8; i++)
    {
        buf[i] = drawing[i];
    }
    for (int i = 1; i <= 8; i++)
    {
        buf[i-1] = ~buf[i-1];
        matrix7219_DisplayWrite(matrix, i, buf[i-1]);
        HAL_DelayMs(delay);
    }
}

void matrix7219_AnimationShift(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing, uint16_t delay)
{
    uint8_t buf[8];

    for (int i = 0; i < 8; i++)
    {
        buf[i] = drawing[i];
    }
    matrix7219_DisplayWriteFull(matrix, drawing);
    
    for (int i = 0; i <8; i++)
    {
        for (int j = 0; j<8; j++)
        {           
            buf[j] = buf[j] >> 1;
        }
        for (int j = 1; j <= 8; j++)
        {
            matrix7219_DisplayWrite(matrix, j, buf[j-1]);
        }
        HAL_DelayMs(delay);   
    }
}

void matrix7219_DisplaySaveFrame(matrix7219_DisplayHandleTypeDef* matrix, uint8_t* drawing)
{
    for (int i = 0; i < 8; i++)
    {
        matrix->frame[i] = drawing[i];
    }
}

void matrix7219_DisplayDrawDot(matrix7219_DisplayHandleTypeDef* matrix, uint8_t row, uint8_t column)
{
    if (row <= 7 && row >=0 && column >=0 && column <=7)
    {
        matrix->frame[row] = (matrix->frame[row])|(0b10000000>>column);
        matrix7219_DisplayWrite(matrix, row+1, matrix->frame[row]);
    }
    else
    {
        xprintf("Invalid value for row or column: 0 <= i <= 7");
    }
}

/* 
00100000
11001100
11101100
*/