#ifndef _UART_H
#define _UART_H

#define uint unsigned int
#define uchar unsigned char
#define uint32 unsigned long

#define MAIN_FOSC  22118400L         //系统频率
#define BRT2       115200			//串口2波特率
#define TMB        (65536-(MAIN_FOSC/BRT2)/4)   //定时器2的计数值

#define BRT1    115200				//串口1波特率
#define TMA    (65536-(MAIN_FOSC/BRT1)/4)       //定时器1的计数值

void UART1_config(void);
void UART2_config(void);
void Uart1Putc(uchar dat);
void Uart2Putc(uchar dat);
void PrintString1(uchar *puts);
void PrintString2(uchar *puts);
char putchar(char c);
#endif