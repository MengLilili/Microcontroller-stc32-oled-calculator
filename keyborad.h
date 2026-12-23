#include  "STC32G.H"
#ifndef __KEYBORD_H__
#define __KEYBORD_H__

#define MAIN_Fosc  22118400L

#define u8 unsigned char
#define u16 unsigned int
#define u32 unsigned long int
//extern u8 keyvalue;


////列的定义
//#define P_Column_1		P05
//#define P_Column_2 		P06
//#define P_Column_3 		P07
//#define P_Column_4 		P10
//#define P_Column_5 		P11

////行的定义
//#define P_Rank_1 		P00
//#define P_Rank_2 		P01
//#define P_Rank_3		P02
//#define P_Rank_4	 	P03
//#define P_Rank_5 		P04

u8 Keyborad_scanf(void);
void Keyborad_GPIO_config(void);
void IO_KeyDelay(void);

#endif 