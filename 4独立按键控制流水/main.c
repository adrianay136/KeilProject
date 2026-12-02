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

void main(){
	while(1){
		Delay(1000);
		P2=0x00;
		Delay(1000);
		P2=0x01;
		Delay(1000);
		P2=0x02;
		Delay(1000);
		P2=0x04;
		Delay(1000);
		P2=0x08;
		Delay(1000);
		P2=0x10;
		Delay(1000);
		P2=0x20;
		Delay(1000);
		P2=0x40;
		Delay(1000);
		P2=0x80;
	}
}