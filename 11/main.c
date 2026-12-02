#include <REGX52.H>
#include "Delay.h"

void main(){
	while(1){
		P2_1=0;
		Delay(100);
		P2_1=1;
		Delay(100);
	}
}
