#include <REGX52.H>
#include "Delay.h"

unsigned char matrixkey(){
	unsigned char a=0;
	
	P1=0xff;
	P1_3=0;
	if(P1_7==0){Delay(20);while(P1_7==0);Delay(20);a=1;}
	if(P1_6==0){Delay(20);while(P1_6==0);Delay(20);a=5;}
	if(P1_5==0){Delay(20);while(P1_5==0);Delay(20);a=9;}
	if(P1_4==0){Delay(20);while(P1_4==0);Delay(20);a=13;}
	
	P1=0xff;
	P1_2=0;
	if(P1_7==0){Delay(20);while(P1_7==0);Delay(20);a=2;}
	if(P1_6==0){Delay(20);while(P1_6==0);Delay(20);a=6;}
	if(P1_5==0){Delay(20);while(P1_5==0);Delay(20);a=10;}
	if(P1_4==0){Delay(20);while(P1_4==0);Delay(20);a=14;}
	
	P1=0xff;
	P1_1=0;
	if(P1_7==0){Delay(20);while(P1_7==0);Delay(20);a=3;}
	if(P1_6==0){Delay(20);while(P1_6==0);Delay(20);a=7;}
	if(P1_5==0){Delay(20);while(P1_5==0);Delay(20);a=11;}
	if(P1_4==0){Delay(20);while(P1_4==0);Delay(20);a=15;}
	
	P1=0xff;
	P1_0=0;
	if(P1_7==0){Delay(20);while(P1_7==0);Delay(20);a=4;}
	if(P1_6==0){Delay(20);while(P1_6==0);Delay(20);a=8;}
	if(P1_5==0){Delay(20);while(P1_5==0);Delay(20);a=12;}
	if(P1_4==0){Delay(20);while(P1_4==0);Delay(20);a=16;}
	
	return a;
}