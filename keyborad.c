#include "keyborad.h"
#include "delay.h"

void Keyborad_GPIO_config(void)
{	
	P0M1 = 0x00;   P0M0 = 0x00;   //设置为准双向口 
    P1M1 = 0x00;   P1M0 = 0x00;   //设置为准双向口
	P1 = 0x03;
	P0 = 0xE0;
}
void IO_KeyDelay(void)
{
    _nop_();
	_nop_();
}
// 行：P0.0 ~ P0.4
// 列：P0.5 ~ P1.1
u8 Keyborad_scanf(void)
{
	u8 keyvalue;		//temp：P0值缓存，keyvalue:按键号
	keyvalue=25;
	P00=0;P01=0;P02=0;P03=0;P04=0;
	IO_KeyDelay();
	if(P05==0 || P06==0 || P07==0 || P10==0 || P11==0)
	{
		delay_ms(10);				//按键去抖	
		P00=0;P01=1;P02=1;P03=1;P04=1;	//第1行
		IO_KeyDelay();		
		if(P05==0)
		{
			keyvalue=0;
		}
		else if(P06==0)
		{
			keyvalue=1;
		}
		else if(P07==0)
		{
			keyvalue=2;
		}
		else if(P10==0)
		{
			keyvalue=3;
		}	
		else if(P11==0)
		{
			keyvalue=4;
		}	
		P00=1;P01=0;P02=1;P03=1;P04=1;	//第2行
		IO_KeyDelay();		
		if(P05==0)
		{
			keyvalue=5;
		}
		else if(P06==0)
		{
			keyvalue=6;
		}
		else if(P07==0)
		{
			keyvalue=7;
		}
		else if(P10==0)
		{
			keyvalue=8;
		}	
		else if(P11==0)
		{
			keyvalue=9;
		}	
		P00=1;P01=1;P02=0;P03=1;P04=1;	//第3行
		IO_KeyDelay();		
		if(P05==0)
		{
			keyvalue=10;
		}
		else if(P06==0)
		{
			keyvalue=11;
		}
		else if(P07==0)
		{
			keyvalue=12;
		}
		else if(P10==0)
		{
			keyvalue=13;
		}	
		else if(P11==0)
		{
			keyvalue=14;
		}	
		P00=1;P01=1;P02=1;P03=0;P04=1;	//第4行
		IO_KeyDelay();		
		if(P05==0)
		{
			keyvalue=15;
		}
		else if(P06==0)
		{
			keyvalue=16;
		}
		else if(P07==0)
		{
			keyvalue=17;
		}
		else if(P10==0)
		{
			keyvalue=18;
		}	
		else if(P11==0)
		{
			keyvalue=19;
		}	
		P00=1;P01=1;P02=1;P03=1;P04=0;	//第5行
		IO_KeyDelay();		
		if(P05==0)
		{
			keyvalue=20;
		}
		else if(P06==0)
		{
			keyvalue=21;
		}
		else if(P07==0)
		{
			keyvalue=22;
		}
		else if(P10==0)
		{
			keyvalue=23;
		}	
		else if(P11==0)
		{
			keyvalue=24;
		}			
	}
	return keyvalue;								//返回按键号
}

