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