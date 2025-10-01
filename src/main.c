#include "matrix7219.h"

//MAX7219 expects the data in 16 bit format

SPI_HandleTypeDef hspi0;
matrix7219_DisplayHandleTypeDef matrix;

void SystemClock_Config(void);
static void SPI0_Init(void);


int main()
{
    uint8_t charData[][8] = {
    {0x00, 0x1c, 0x22, 0x22, 0x22, 0x22, 0x1c, 0x00},  // 0 
    {0x00, 0x08, 0x18, 0x08, 0x08, 0x08, 0x7e, 0x00},  // 1 
    {0x00, 0x1c, 0x22, 0x04, 0x08, 0x10, 0x3e, 0x00},  // 2 
    {0x18, 0x24, 0x04, 0x08, 0x04, 0x24, 0x18, 0x00},  // 3 
    {0x00, 0x24, 0x24, 0x24, 0x3c, 0x04, 0x04, 0x00},  // 4 
    {0x3c, 0x20, 0x20, 0x38, 0x04, 0x04, 0x3c, 0x00},  // 5 
    {0x00, 0x1c, 0x20, 0x38, 0x24, 0x24, 0x18, 0x00},  // 6 
    {0x00, 0x3e, 0x02, 0x04, 0x08, 0x10, 0x20, 0x00},  // 7 
    {0x1c, 0x22, 0x22, 0x1c, 0x22, 0x22, 0x1c, 0x00},  // 8 
    {0x1c, 0x22, 0x22, 0x1e, 0x04, 0x08, 0x10, 0x00},  // 9 
    {0x00, 0x3c, 0x42, 0x42, 0x7e, 0x42, 0x42, 0x00},  // A 
    {0x38, 0x24, 0x24, 0x38, 0x24, 0x24, 0x38, 0x00},  // B 
    {0x00, 0x1c, 0x20, 0x20, 0x20, 0x20, 0x1c, 0x00},  // C 
    {0x00, 0x3c, 0x22, 0x22, 0x22, 0x22, 0x3c, 0x00},  // D
    {0x3c, 0x20, 0x20, 0x3c, 0x20, 0x20, 0x3c, 0x00},  // E
    {0x00, 0x24, 0x24, 0x24, 0x3c, 0x24, 0x24, 0x00},  // H
    {0x1c, 0x20, 0x20, 0x18, 0x04, 0x04, 0x38, 0x00}   // S
    };

    SystemClock_Config();

    UART_Init(UART_0, 3333, UART_CONTROL1_TE_M | UART_CONTROL1_M_8BIT_M, 0, 0);

    SPI0_Init();

    matrix7219_DisplayInit(&matrix, NO_DECODE, 0x02, SCAN_07, NORMAL_OPERATION, NO_TEST, &hspi0);


    while(1){
        for (int i = 0; i<8; i++)
        {
            for (int j = 0; j<8; j++)
            {
                matrix7219_DisplayDrawDot(&matrix, i, j);
                HAL_DelayMs(150);
                matrix7219_DisplayClear(&matrix);

            }
        }
    }
}



void SystemClock_Config(void)
{
    PCC_InitTypeDef PCC_OscInit = {0};

    PCC_OscInit.OscillatorEnable = PCC_OSCILLATORTYPE_ALL;
    PCC_OscInit.FreqMon.OscillatorSystem = PCC_OSCILLATORTYPE_OSC32M;
    PCC_OscInit.FreqMon.ForceOscSys = PCC_FORCE_OSC_SYS_UNFIXED;
    PCC_OscInit.FreqMon.Force32KClk = PCC_FREQ_MONITOR_SOURCE_OSC32K;
    PCC_OscInit.AHBDivider = 0;
    PCC_OscInit.APBMDivider = 0;
    PCC_OscInit.APBPDivider = 0;
    PCC_OscInit.HSI32MCalibrationValue = 128;
    PCC_OscInit.LSI32KCalibrationValue = 8;
    PCC_OscInit.RTCClockSelection = PCC_RTC_CLOCK_SOURCE_AUTO;
    PCC_OscInit.RTCClockCPUSelection = PCC_CPU_RTC_CLOCK_SOURCE_OSC32K;
    HAL_PCC_Config(&PCC_OscInit);
}

static void SPI0_Init(void)
{
    hspi0.Instance = SPI_0;

    /* Режим SPI */
    hspi0.Init.SPI_Mode = HAL_SPI_MODE_MASTER;

    /* Настройки */
    hspi0.Init.CLKPhase = SPI_PHASE_ON;
    hspi0.Init.CLKPolarity = SPI_POLARITY_HIGH;
    hspi0.Init.ThresholdTX = 4;

    /* Настройки для ведущего */
    hspi0.Init.BaudRateDiv = SPI_BAUDRATE_DIV32;
    hspi0.Init.Decoder = SPI_DECODER_NONE;
    hspi0.Init.ManualCS = SPI_MANUALCS_ON;
    hspi0.Init.ChipSelect = SPI_CS_0;      

    if (HAL_SPI_Init(&hspi0) != HAL_OK)
    {
        xprintf("SPI_Init_Error\n");
    }
}

