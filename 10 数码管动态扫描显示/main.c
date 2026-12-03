#include <REGX52.H>
#include <intrins.h>
void Delay(unsigned int ms)		//@11.0592MHz
{
	unsigned char i, j;
	while(ms){
	_nop_();
	i = 2;
	j = 199;
	do
	{
		while (--j);
	} while (--i);
	ms--;
	}
}

unsigned char zi[]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

void xian(unsigned char wei,shu){
	switch(wei){
		case 1:P2_4=1;P2_3=1;P2_2=1;break;
		case 2:P2_4=1;P2_3=1;P2_2=0;break;
		case 3:P2_4=1;P2_3=0;P2_2=1;break;
		case 4:P2_4=1;P2_3=0;P2_2=0;break;
		case 5:P2_4=0;P2_3=1;P2_2=1;break;
		case 6:P2_4=0;P2_3=1;P2_2=0;break;
		case 7:P2_4=0;P2_3=0;P2_2=1;break;
		case 8:P2_4=0;P2_3=0;P2_2=0;break;
	}
	P0=zi[shu];
//	Delay(1);
//	P0=0x00;
}

void main(){
		
	while(1){
		Delay(1);
		xian(1,1);
		Delay(1);
		xian(2,2);
		Delay(1);
		xian(3,3);
		Delay(1);
		xian(4,4);
		Delay(1);
		xian(5,5);
		Delay(1);
		xian(6,6);
		Delay(1);
		xian(7,7);
		Delay(1);
		xian(8,8);
	}
}	