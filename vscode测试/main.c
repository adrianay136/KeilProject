#include <REGX52.H>
#include "Delay.h"
#include "LCD1602.h"
#include "Key.h"
#include "matrixkey.h"
#include "Timer0.h"

void main()
{
    unsigned char key;
    LCD1602_Init();
    Timer_0 Init();
    while (1)
    {
        key = MatrixKey();
        if (key != 0xFF)
        {
            LCD_ShowNum(1, 1, key, 2);
            Delay_ms(200);
        }
    }
}
