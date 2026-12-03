#include <REGX52.H>

void Delay(unsigned int ms)		//@11.0592MHz
{
	unsigned char i, j;
	while(ms){

	i = 2;
	j = 199;
	do
	{
		while (--j);
	} while (--i);
	ms--;
	}
}
unsigned char a;
void main(){
	P2=~(0x01);
	while(1){
		
		if(P3_1==0)
		{
			Delay(20);
			while(P3_1==0);
			Delay(20);
			a++;
			if(a>=8)
				a=0;
			P2=~(0x01<<a);
			
		}
		if(P3_0==0)
		{
			Delay(20);
			while(P3_0==0);
			Delay(20);
			if(a==0)
				a=7;
			else
				a--;
			P2=~(0x01<<a);
		}
	}
}