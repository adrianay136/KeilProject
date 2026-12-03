#include <REGX52.H>
#include "LCD1602.h"
#include "Delay.h"

//int time=0;
void main(){
	LCD1602_Init();
	while(1){
//		time++;
//		Delay(1000);
		LCD1602_ShowString(1,1,"LOVE YOU");
	}
}