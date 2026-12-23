#ifndef __delay_h__
#define __delay_h__

#define MAIN_Fosc        22118400L   //定义主时钟（精确计算115200波特率）

//@22.1184MHz
void Delay30us();
void Delay2us();		
void Delay8us();
void Delay25us();	
void Delay40us();		
void delay_ms(unsigned char ms);
void delay1000ms();
#endif