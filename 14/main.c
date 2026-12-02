#include <REGX52.H>
#include "Delay.h"
#include "LCD1602.h"
#include "matrixkey.h"

unsigned char keynum;
unsigned int password,num=0;

void main(){
	LCD1602_Init();
	LCD1602_ShowString(1,1,"Password:");
	while(1){
		keynum=matrixkey();
		if(keynum){
			if(keynum<=10){
				if(num<4){
					password*=10;
					password+=keynum%10;
				}
				num++;
			}
			LCD1602_ShowNum(2,1,password,4);
			if(keynum==11){
				if(password==1234){
					LCD1602_ShowString(1,13,"OK!");
				}
				else{
					LCD1602_ShowString(1,13,"NO!");
					password=0;
					num=0;
					LCD1602_ShowNum(2,1,password,4);
				}
			}
			if(keynum==12){
				password=0;
				num=0;
				LCD1602_ShowNum(2,1,password,4);
			}
		}
	}
}
