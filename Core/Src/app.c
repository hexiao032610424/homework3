#include "app.h"
#include "usbd_cdc_if.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


volatile int la=0;
volatile int lb=0;
static volatile int Sentence_Flag=0;
static volatile int Character_Flag=0;
volatile int Collact_Finish=0;
static char line[2][33];
uint8_t best_len=0;
char *best;


void servo_set_angle(uint8_t deg)
{
    uint32_t pulse;

    if (deg > 180) deg = 180;
    pulse = 500 + (uint32_t)deg * 2000 / 180;

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, pulse);
}



uint8_t RCR8_Count(uint8_t crc,uint8_t data)
{
	crc^=data;
	for(uint8_t i=0;i<8;i++)
	{
		if(crc&0x80)
			crc=(crc<<1)^0x07;
		else
			crc=crc<<1;
		
	}
	return crc;
}

uint8_t RCR_Calculate(uint8_t x,uint8_t y)
{
	uint8_t crc=0x00;
	crc=RCR8_Count(crc,x);
	crc=RCR8_Count(crc,y);
	return crc;
}

void proto_feed(uint8_t *b)
{
	if(User_Mode_Flag==1||User_Mode_Flag==0)
	{
		if(b[0]==0xA5)
		{
			if(RCR_Calculate(b[0],b[1])==b[2])
			{
				Adjust_Flag=1;
				Adjust_Message=b[1];
			}
			else
			{	
				Wrong_Type_Flag=1;
			}
		}
		else
		{	
			Wrong_Type_Flag=0;
		}
	}
}

void Data_Collact_Reset(void)
{
	Sentence_Flag=0;
	Character_Flag=0;
	Collact_Finish=0;
	line[0][0]='\0';
	line[1][0]='\0';
	best_len=0;
	best=&line[0][0];
	la=0;
    lb=0;
}

void Data_Collact(uint8_t b)
{
	if(b=='\r')
		return;
	if(b=='\n')
	{
		if(Sentence_Flag==0)
		{
			line[Sentence_Flag][Character_Flag]='\0';
			Sentence_Flag=1;
			la=Character_Flag;
			Character_Flag=0;
			return;
		}
		if(Sentence_Flag==1)
		{
			line[Sentence_Flag][Character_Flag]='\0';
			lb=Character_Flag;
			Sentence_Flag=0;
			Character_Flag=0;
			Collact_Finish=1;
			return;
		}
	}
	line[Sentence_Flag][Character_Flag]=b;
	Character_Flag++;
	
}

void Best_Sellect(void)
{
	int i=0;
	int j=0;
	int k=0;
	best_len=0;
	best=&line[0][0];
	for(i=0;i<la;i++)
	{
		for(j=0;j<lb;j++)
		{
			for(;i+k<la&&j+k<lb&&line[0][i+k]==line[1][j+k];)
			{
				k++;
			}
			if(k>best_len)
			{
				best_len=k;
				best=&line[0][i];
			}
			k=0;
		}
		
	}
	
}
