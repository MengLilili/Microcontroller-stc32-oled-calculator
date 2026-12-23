#include  "STC32G.H"
#include  "UART.H"
#include  "delay.h"
#include  "stdio.h"
#include  "oled.h"
#include  "bmp.h"
#include  "keyborad.h"
#include  "math.h"
#include  "string.h"

#define MAIN_Fosc  22118400L

#define u8 unsigned char
#define u16 unsigned int
#define u32 unsigned long int
	
u8 KeyTab[26]={
		'D','C','N','+','N',
		'7','8','9','-','N',
		'4','5','6','*','N',
		'1','2','3','/','N',
		'_','0','.','=','N',
		'N'
};

u8 FloatInputData1[20];
u8 FloatInputData2[20];
u8 ShowResultData[20];

//	    	INPUT1		OP		INPUT2		RESULT           
//INPUT1				+-*/                 (=)
//OP                       		  0~9        (=)
//INPUT2          	   (+-*/)                 = 
//RESULT	0~9        (+-*/)             
// 'C':	   INPUT1    InputData1/2=0,ResultData=0,Op=0	
// 'D':	   INPUT1  	  INPUT1   INPUT2/OP	
// '_':	   INPUT1     	        INPUT2	 
// '.':	   INPUT1     	        INPUT2    				


long int	InputData1;
long float	Input_Data1;
long int	InputData2;
long float	Input_Data2;
long int	ResultData;
long float	Result_Data;

u8	 Op;		//+-*/ 0

u8 Mode;
#define	INPUT1_MODE 	0
#define	OP_MODE 		1
#define	INPUT2_MODE 	2
#define	RESULT_MODE 	3

u8 flag_float1=0;
u8 float_number1=0;//小数位数
u8 total_number1=0;//总位数
u8 flag_float2=0;
u8 float_number2=0;//小数位数
u8 total_number2=0;//总位数
u8 KeyValueLast;
u8 str[20];
/***
// 函数: void GPIO_config(void)
// 描述: IO配置函数
// 参数: none.
// 返回: none.
***/
void GPIO_config(void)
{
	//系统初始化
    WTST = 0;  //设置程序指令延时参数，赋值为0可将CPU执行指令的速度设置为最快
    EAXFR = 1; //扩展寄存器(XFR)访问使能
    CKCON = 0; //提高访问XRAM速度

    RSTFLAG |= 0x04;   //设置硬件复位后需要检测P3.2的状态选择运行区域，否则硬件复位后进入USB下载模式

    P0M1 = 0x00;   P0M0 = 0x00;   //设置为准双向口 
    P1M1 = 0x00;   P1M0 = 0x00;   //设置为准双向口
    P2M1 = 0x00;   P2M0 = 0x00;   //设置为准双向口
    P3M1 = 0x00;   P3M0 = 0x00;   //设置为准双向口
    P4M1 = 0x00;   P4M0 = 0x00;   //设置为准双向口
    P5M1 = 0x00;   P5M0 = 0x00;   //设置为准双向口
    P6M1 = 0x00;   P6M0 = 0x00;   //设置为准双向口
    P7M1 = 0x00;   P7M0 = 0x00;   //设置为准双向口
	
}

/***
* 函数: long int GegIntegerDataFromArray(u8 Integer[],u8 IntegerDataLength)
* 描述: 将数组中的整数取出
* 参数: Integer[]:传入数组，IntegerDataLength：整数长度
* 返回: InputData1: 整数.
***/
long int GegIntegerDataFromArray(u8 Integer[20],u8 IntegerDataLength)
{
	u8 i;
	long int IntegerData=0;
	for(i=1;i<IntegerDataLength;i++)//拿出INPUT1整数值
	{
		IntegerData=IntegerData*10+Integer[i]-'0';
	}
	if(Integer[0]=='-')
		IntegerData=IntegerData*(-1);
	memset(Integer,0,sizeof(Integer));			
	return IntegerData;
}

/***
* 函数: long int GegDotDataFromArray(u8 Dot[],u8 DotDataLength)
* 描述: 将数组中的整数取出
* 参数: none.
* 返回: InputData1: 整数.
***/
long float GegDotDataFromArray(u8 Dot[20],u8 DotDataLength)
{
	u8 i,j=0,k;
	long float DotData=0;
	k=strlen(FloatInputData1);
	if(strlen(FloatInputData1)>9)
		k=9;
	for(i=k-DotDataLength;i<k;i++)//拿出INPUT1整数值
	{
		DotData=DotData+(Dot[i]-'0')*pow(0.1,++j);
	}
	if(Dot[0]=='-')
		DotData=DotData*(-1);
	memset(Dot,0,sizeof(Dot));	
	return DotData;	
}

/***
* 函数: void GPIO_config(void)
* 描述: IO配置函数
* 参数: none.
* 返回: none.
***/
void KeyCtrl(void)
{
	u8 t;
	u8 Key;
	t=Keyborad_scanf();
	if(KeyValueLast==25 && t!=25)
	{
		Key=KeyTab[t];
		if(Mode==INPUT1_MODE)
		{	
			if(Key>='0' && Key<='9')
			{		
				if(total_number1<8)
				{
					total_number1++;//总位数+1
					FloatInputData1[total_number1]=Key;
					if(flag_float1==1)	//小数
					{
						float_number1++;//小数位数+1
					}	
				}
			}
			else if(Key=='+'||Key=='-'||Key=='*'||Key=='/')
			{	
				Op=Key;
				Mode=OP_MODE;
			}
			else if(Key=='_')
			{
				if(FloatInputData1[0]=='-')
					FloatInputData1[0]=' ';
				else
					FloatInputData1[0]='-';
			}
			else if(Key=='.')
			{
				flag_float1=1;
				float_number1=0;	
				total_number1++;//总位数+1，小数点也占位数
				FloatInputData1[total_number1]='.';
			}
			else if(Key=='=')
			{
			}
			else if(Key=='C')
			{
				InputData1=0;
				InputData2=0;
				ResultData=0;
				Input_Data1=0;
				Input_Data2=0;
				Result_Data=0;
				flag_float1=0;
				float_number1=0;
				total_number1=0;
				flag_float2=0;
				float_number2=0;
				total_number2=0;					
				Op=0;		
				OLED_Clear(); 	
				//将数组清空
				memset(FloatInputData1,0,sizeof(FloatInputData1));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				memset(FloatInputData2,0,sizeof(FloatInputData2));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				memset(ShowResultData,0,sizeof(ShowResultData));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				FloatInputData1[0]=' ';
				FloatInputData2[0]=' ';
				ShowResultData[0]=' ';
			}
			else if(Key=='D')
			{
				if(total_number1>0)
				{
					if(FloatInputData1[total_number1]!='.')
					{
						if(float_number1==0)
						{
							flag_float1=0;
						}
						else
						{
							float_number1--;
						}					
					}
					FloatInputData1[total_number1]=' ';
					total_number1--;
				}
			}			
		}
		else if(Mode==OP_MODE)
		{
			if(Key>='0' && Key<='9')
			{		
				Mode=INPUT2_MODE;
				OLED_Clear(); 
				flag_float2=0;
				float_number2=0;
				total_number2=1;	
				FloatInputData2[0]=' ';
				FloatInputData2[total_number2]=Key;
			}
			else if(Key=='+'||Key=='-'||Key=='*'||Key=='/')
			{
				Op=Key;
			}
			else if(Key=='=')
			{
			}
			else if(Key=='C')
			{
				InputData1=0;
				InputData2=0;
				ResultData=0;
				Input_Data1=0;
				Input_Data2=0;
				Result_Data=0;
				flag_float1=0;
				float_number1=0;
				total_number1=0;
				flag_float2=0;
				float_number2=0;
				total_number2=0;					
				Op=0;		
				OLED_Clear(); 	
				//将数组清空
				memset(FloatInputData1,0,sizeof(FloatInputData1));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				memset(FloatInputData2,0,sizeof(FloatInputData2));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				memset(ShowResultData,0,sizeof(ShowResultData));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				FloatInputData1[0]=' ';
				FloatInputData2[0]=' ';
				ShowResultData[0]=' ';
				Mode=INPUT1_MODE;
			}
			else if(Key=='D')
			{
				Op=0;
				Mode=INPUT1_MODE;
			}	
		}
		else if(Mode==INPUT2_MODE)
		{
			if(Key>='0' && Key<='9')
			{		
				if(total_number2<8)
				{
					total_number2++;//总位数+1
					FloatInputData2[total_number2]=Key;		
					if(flag_float2==1)	//小数
					{
						float_number2++;//小数位数+1
					}
				}
			}
			else if(Key=='+'||Key=='-'||Key=='*'||Key=='/')
			{		
			}
			else if(Key=='_')
			{
				if(FloatInputData2[0]=='-')
					FloatInputData2[0]=' ';
				else
					FloatInputData2[0]='-';
			}
			else if(Key=='.')
			{
				flag_float2=1;
				float_number2=0;	
				total_number2++;//总位数+1，小数点也占位数
				FloatInputData2[total_number2]='.';
			}
			else if(Key=='=')
			{
				memset(ShowResultData,0,sizeof(ShowResultData));
				OLED_Clear(); 
				if(Op=='+')
				{
					u8 i;
					if(flag_float1==1)//有小数
					{
						u8 lenght=total_number1-float_number1;
						InputData1=GegIntegerDataFromArray(FloatInputData1,lenght);
						Input_Data1=GegDotDataFromArray(FloatInputData1,float_number1);
					}
					else
					{
						u8 lenght=total_number1+1;
						InputData1=GegIntegerDataFromArray(FloatInputData1,lenght);
					}
					if(flag_float2==1)//有小数
					{
						u8 lenght=total_number2-float_number2;
						InputData2=GegIntegerDataFromArray(FloatInputData2,lenght);
						Input_Data2=GegDotDataFromArray(FloatInputData2,float_number1);
					}
					else
					{
						u8 lenght=total_number2+1;
						InputData2=GegIntegerDataFromArray(FloatInputData2,lenght);
					}
					
					ResultData=InputData1+InputData2;//整数和
					Result_Data=Input_Data1+Input_Data2;//小数和
					ResultData=ResultData+(int)Result_Data;
					Result_Data=Result_Data-(int)Result_Data;
					if(ResultData>0 || (ResultData==0 && Result_Data>=0))
					{
						sprintf((u8*)ShowResultData," %ld",ResultData);
						if(Result_Data!=0)
						{
							sprintf((u8*)str," %lg",Result_Data);
							for(i=2;i<strlen(str);i++)
							{
								ShowResultData[strlen(ShowResultData)]=str[i];//拼接整数和小数	
							}
						}
					}
					else if(ResultData<0 || (ResultData==0 && Result_Data<0))
					{
						sprintf((u8*)ShowResultData,"%ld",ResultData);
						if(Result_Data!=0)
						{
							sprintf((u8*)str,"%lg",Result_Data);
							for(i=2;i<strlen(str);i++)
							{
								ShowResultData[strlen(ShowResultData)]=str[i];//拼接整数和小数	
							}
						}
					}
				}
				else if(Op=='-')
				{
					u8 i;
					if(flag_float1==1)//有小数
					{
						u8 lenght=total_number1-float_number1;
						InputData1=GegIntegerDataFromArray(FloatInputData1,lenght);
						Input_Data1=GegDotDataFromArray(FloatInputData1,float_number1);
					}
					else
					{
						u8 lenght=total_number1+1;
						InputData1=GegIntegerDataFromArray(FloatInputData1,lenght);
					}
					if(flag_float2==1)//有小数
					{
						u8 lenght=total_number2-float_number2;
						InputData2=GegIntegerDataFromArray(FloatInputData2,lenght);
						Input_Data2=GegDotDataFromArray(FloatInputData2,float_number1);
					}
					else
					{
						u8 lenght=total_number2+1;
						InputData2=GegIntegerDataFromArray(FloatInputData2,lenght);
					}
					ResultData=InputData1-InputData2;//整数差
					Result_Data=Input_Data1-Input_Data2;//小数差
					if(ResultData>0)//借位
					{
						if(Result_Data<0)
							ResultData=ResultData-1;
						else
							ResultData=ResultData+(int)Result_Data;
					}
					if(ResultData<0)//进位
					{
						if(Result_Data>0)
							ResultData=ResultData+1;
						else
							ResultData=ResultData+(int)Result_Data;
					}
					Result_Data=Result_Data-(int)Result_Data;//新的小数值
					if(ResultData>0 || (ResultData==0 && Result_Data>=0))
					{
						sprintf((u8*)ShowResultData," %ld",ResultData);
						if(Result_Data!=0)
						{
							sprintf((u8*)str," %lg",Result_Data);
							for(i=2;i<strlen(str);i++)
							{
								ShowResultData[strlen(ShowResultData)]=str[i];//拼接整数和小数	
							}
						}
					}
					else if(ResultData<0 || (ResultData==0 && Result_Data<0))
					{
						sprintf((u8*)ShowResultData,"%ld",ResultData);
						if(Result_Data!=0)
						{
							sprintf((u8*)str,"%lg",Result_Data);
							for(i=2;i<strlen(str);i++)
							{
								ShowResultData[strlen(ShowResultData)]=str[i];//拼接整数和小数	
							}
						}
					}
				}
				else if(Op=='*')
				{
					if(flag_float1==1)//有小数
					{
						u8 lenght=total_number1-float_number1;
						InputData1=GegIntegerDataFromArray(FloatInputData1,lenght);
						Input_Data1=GegDotDataFromArray(FloatInputData1,float_number1);
					}
					else
					{
						u8 lenght=total_number1+1;
						InputData1=GegIntegerDataFromArray(FloatInputData1,lenght);
					}
					if(flag_float2==1)//有小数
					{
						u8 lenght=total_number2-float_number2;
						InputData2=GegIntegerDataFromArray(FloatInputData2,lenght);
						Input_Data2=GegDotDataFromArray(FloatInputData2,float_number1);
					}
					else
					{
						u8 lenght=total_number2+1;
						InputData2=GegIntegerDataFromArray(FloatInputData2,lenght);
					}
					
					if(Input_Data1==0&&Input_Data2==0)//无小数
					{
						ResultData=InputData1*InputData2;//整数积
						if(ResultData>0)
							sprintf((u8*)ShowResultData," %ld",ResultData);	
						else
							sprintf((u8*)ShowResultData,"%ld",ResultData);	
					}
					else
					{
						Input_Data1=InputData1+Input_Data1;
						Input_Data2=InputData2+Input_Data2;
						Result_Data=Input_Data1*Input_Data2;
						if(Result_Data>0)
							sprintf((u8*)ShowResultData," %lg",Result_Data);	
						else
							sprintf((u8*)ShowResultData,"%lg",Result_Data);	
					}
				}
				else if(Op=='/')
				{
					if(flag_float1==1)//有小数
					{
						u8 lenght=total_number1-float_number1;
						InputData1=GegIntegerDataFromArray(FloatInputData1,lenght);
						Input_Data1=GegDotDataFromArray(FloatInputData1,float_number1);
					}
					else
					{
						u8 lenght=total_number1+1;
						InputData1=GegIntegerDataFromArray(FloatInputData1,lenght);
					}
					if(flag_float2==1)//有小数
					{
						u8 lenght=total_number2-float_number2;
						InputData2=GegIntegerDataFromArray(FloatInputData2,lenght);
						Input_Data2=GegDotDataFromArray(FloatInputData2,float_number1);
					}
					else
					{
						u8 lenght=total_number2+1;
						InputData2=GegIntegerDataFromArray(FloatInputData2,lenght);
					}
					if(Input_Data2!=0 || Input_Data1!=0)//小数部分不为0
					{
						//小数积
						if(InputData2+InputData2!=0)
						{
							Input_Data1=InputData1+Input_Data1;
							Input_Data2=InputData2+Input_Data2;
							Result_Data=Input_Data1/Input_Data2;
							if(ResultData>0)
								sprintf((u8*)ShowResultData," %lg",Result_Data);	
							else
								sprintf((u8*)ShowResultData,"%lg",Result_Data);	
						}
						else
							OLED_ShowString(0,2," /0 error ");	
					}
					else 
					{
						//整数积
						if(InputData2!=0)
						{
							ResultData=InputData1/InputData2;
							if(ResultData>0)
								sprintf((u8*)ShowResultData," %ld",ResultData);	
							else
								sprintf((u8*)ShowResultData,"%ld",ResultData);	
						}
						else
							OLED_ShowString(0,2," /0 error ");
					}
				}
				Mode=RESULT_MODE;
			}
			else if(Key=='C')
			{
				InputData1=0;
				InputData2=0;
				ResultData=0;
				Input_Data1=0;
				Input_Data2=0;
				Result_Data=0;
				flag_float1=0;
				float_number1=0;
				total_number1=0;
				flag_float2=0;
				float_number2=0;
				total_number2=0;					
				Op=0;		
				OLED_Clear(); 	
				//将数组清空
				memset(FloatInputData1,0,sizeof(FloatInputData1));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				memset(FloatInputData2,0,sizeof(FloatInputData2));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				memset(ShowResultData,0,sizeof(ShowResultData));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				FloatInputData1[0]=' ';
				FloatInputData2[0]=' ';
				ShowResultData[0]=' ';
				Mode=INPUT1_MODE;
			}
			else if(Key=='D')
			{
				if(FloatInputData2[total_number2]!='.')
				{
					if(float_number2==0)
					{
						flag_float2=0;
					}
					else
					{
						float_number2--;
					}								
				}	
				FloatInputData2[total_number2]=' ';
				total_number2--;	
				if(total_number2==0)
				{
					Mode=OP_MODE;			
				}		
			}	
		}
		else if(Mode==RESULT_MODE)
		{
			if(Key>='0' && Key<='9')
			{	
				u8 i;
				Mode=INPUT1_MODE;
				memset(FloatInputData1,0,sizeof(FloatInputData1));
				memset(FloatInputData2,0,sizeof(FloatInputData2));
				InputData1=0;
				Input_Data1=0;
				InputData2=0;
				Input_Data2=0;
				ResultData=0;
				Result_Data=0;
				Op=0;
				flag_float1=0;
				float_number1=0;
				total_number1=strlen(ShowResultData)-1;
				flag_float2=0;
				float_number2=0;
				total_number2=0;
				for(i=0;i<strlen(ShowResultData);i++)
				{
					FloatInputData1[i]=ShowResultData[i];
					if(ShowResultData[i]=='.')
					{
						flag_float1=1;
						float_number1=strlen(ShowResultData)-i-1;
					}
				}
				if(flag_float1==1)//有小数
				{
					float_number1++;
				}
				total_number1++;
				FloatInputData1[total_number1]=Key;
			}
			else if(Key=='+'||Key=='-'||Key=='*'||Key=='/')
			{	
				u8 i;
				Mode=OP_MODE;
				Op=Key;
				memset(FloatInputData1,0,sizeof(FloatInputData1));
				memset(FloatInputData2,0,sizeof(FloatInputData2));
				InputData1=0;
				Input_Data1=0;
				InputData2=0;
				Input_Data2=0;
				ResultData=0;
				Result_Data=0;
				flag_float1=0;
				float_number1=0;
				total_number1=strlen(ShowResultData)-1;
				flag_float2=0;
				float_number2=0;
				total_number2=0;
				for(i=0;i<strlen(ShowResultData);i++)
				{
					FloatInputData1[i]=ShowResultData[i];
					if(ShowResultData[i]=='.')
					{
						flag_float1=1;
						float_number1=strlen(ShowResultData)-i-1;
					}
				}
			}
			else if(Key=='=')
			{
			}
			else if(Key=='C')
			{
				InputData1=0;
				InputData2=0;
				ResultData=0;
				Input_Data1=0;
				Input_Data2=0;
				Result_Data=0;
				flag_float1=0;
				float_number1=0;
				total_number1=0;
				flag_float2=0;
				float_number2=0;
				total_number2=0;					
				Op=0;		
				OLED_Clear(); 	
				//将数组清空
				memset(FloatInputData1,0,sizeof(FloatInputData1));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				memset(FloatInputData2,0,sizeof(FloatInputData2));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				memset(ShowResultData,0,sizeof(ShowResultData));//初始化函数，作用是将某一块内存中的全部设置为指定的值。 				
				FloatInputData1[0]=' ';
				FloatInputData2[0]=' ';
				ShowResultData[0]=' ';
				Mode=INPUT1_MODE;
			}
			else if(Key=='D')
			{
			}					
		}
	}
	KeyValueLast=t;
}

void Display(void)
{
	if(Mode==INPUT1_MODE || Mode==OP_MODE)
	{		
		sprintf((u8*)str,"%9s",FloatInputData1);	
	}
	else if(Mode==INPUT2_MODE)
	{	
		sprintf((u8*)str,"%9s",FloatInputData2);	
	}		
	else if(Mode==RESULT_MODE)
	{
		u8 i;
		sprintf((u8*)str,"%9s",ShowResultData);	
		if(strlen(ShowResultData)>9)//显示数组长度超过9位
		{
			str[0]=ShowResultData[0];			
			for(i=0;i<9;i++)	
			{
				str[9-i]=ShowResultData[strlen(ShowResultData)-i];
			}
			OLED_ShowString(0,2,"flag over");	
		}
	}
	OLED_ShowString(56,0,str);		
		
}



/**********************************************/
void main(void)
{
	GPIO_config();
	UART1_config();
	Keyborad_GPIO_config();
	OLED_Init();			//初始化OLED  
	OLED_Clear(); 
	KeyValueLast=25;
	FloatInputData1[0]=' ';	
	FloatInputData2[0]=' ';	
	ShowResultData[0]=' ';
	InputData1=0;
	InputData2=0;
	ResultData=0;
	Input_Data1=0;
	Input_Data2=0;
	Result_Data=0;
	flag_float1=0;
	float_number1=0;
	total_number1=0;
	flag_float2=0;
	float_number2=0;
	total_number2=0;					
	Op=0;		

	while (1)
	{
		KeyCtrl();
		Display();
	}
}