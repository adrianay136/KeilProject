#include <REGX52.H>
#include "Delay.h"
#include "LCD1602.h"
#include "matrixkey.h"

unsigned char keynum;
void main(){
	LCD1602_Init();
	LCD1602_ShowString(1,1,"MatrixKet=");
	while(1){
		keynum=matrixkey();
		if(keynum){
			LCD1602_ShowNum(2,1,keynum,2);
		}
	}
}
