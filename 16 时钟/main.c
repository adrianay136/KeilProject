#include <REGX52.H>
#include "LCD1602.h"
#include "Delay.h"
#include "Timer0.h"

unsigned char sec,min,hour;

void main()
{
	LCD1602_Init();
	Timer0Init();
	LCD1602_ShowString(1,1,"CLOCK:");
	while(1)
	{
		LCD1602_ShowNum(2,1,hour,2);
		LCD1602_ShowString(2,3,":");
		LCD1602_ShowNum(2,4,min,2);
		LCD1602_ShowString(2,6,":");
		LCD1602_ShowNum(2,7,sec,2);
	}	
}

void Timer0_Routine() interrupt 1
{
    static unsigned int T0Count;
    TL0 = 0x18;        //设置定时初值
    TH0 = 0xFC;        //设置定时初值
    T0Count++;
    if (T0Count >= 1000)
    {
        T0Count = 0;
				sec++;
				if(sec>=60)
				{
					sec=0;
					min++;
					if(min>=60)
					{
						hour++;
						min=0;
						if(hour>=24)
						{
							hour=0;
						}
					}
				}
    }
}