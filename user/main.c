/* ============================================================
 *  STM32 + NRF24L01  ->  telesky USB dongle
 *
 *  RF params (must match the dongle factory config):
 *      2.400GHz (RF_CH 0), 2Mbps, 0dBm
 *      5-byte address 0xFF 0xFF 0xFF 0xFF 0xFF
 *      16-bit CRC, 32-byte fixed payload, auto-ACK on
 *
 *  Payload layout: byte0 = number of user bytes (1..31),
 *                  byte1..byte31 = user data.
 *
 *  This demo sends "HELLO" every 500 ms.
 *  On the PC open the dongle COM port at 9600 8N1 -> "HELLO".
 * ============================================================ */

#include "stm32f10x.h"
#include "NRF24L01.h"
#include "delay.h"
#include "OLED.h"  
#include <stdio.h>
static uint8_t TxData[NRF24L01_DATA_LEN];


void ADCinit(){
	ADC_InitTypeDef ADCstructure;
	ADCstructure.ADC_ContinuousConvMode=ENABLE;
	ADCstructure.ADC_DataAlign=ADC_DataAlign_Right;
	ADCstructure.ADC_ExternalTrigConv=ADC_ExternalTrigConv_None;
	ADCstructure.ADC_Mode=ADC_Mode_Independent;
	ADCstructure.ADC_NbrOfChannel=1;
	ADCstructure.ADC_ScanConvMode=DISABLE;
	ADC_Init(ADC1,&ADCstructure);
	ADC_Init(ADC2,&ADCstructure);


	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure );
	
	ADC_RegularChannelConfig(ADC1,ADC_Channel_1,1,ADC_SampleTime_55Cycles5);

	ADC_Cmd(ADC1, ENABLE);
		ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));  
    ADC_StartCalibration(ADC1);                 
    while(ADC_GetCalibrationStatus(ADC1));      
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);

}
int X1rece(){
	int adc_val=0;
//	int adc_view=0;
//	int flag=1;
	ADC_RegularChannelConfig(ADC1,ADC_Channel_1,1,ADC_SampleTime_55Cycles5);//X1 connect PA1
	while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	adc_val =ADC_GetConversionValue(ADC1);
//	if(adc_val>2009){adc_view=adc_val-2009;flag=1;}
//	else{adc_view=-(adc_val-2009);flag=0;}
//	
//	
//	if(flag==1){OLED_ShowString(2,4,"+");}
//	else{OLED_ShowString(2,4,"-");}
//	OLED_ShowNum(2, 5, adc_view, 4);
//	OLED_ShowString(2,2,"Y:");
	    
						
	
return adc_val;

    }
int X2rece(){
	int adc_val=0;
//	int adc_view=0;
//	int flag=1;
	ADC_RegularChannelConfig(ADC1,ADC_Channel_3,1,ADC_SampleTime_55Cycles5);//X1 connect PA1
	while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	adc_val =ADC_GetConversionValue(ADC1);
//	if(adc_val>2009){adc_view=adc_val-2009;flag=1;}
//	else{adc_view=-(adc_val-2009);flag=0;}
//	
//	
//	if(flag==1){OLED_ShowString(2,4,"+");}
//	else{OLED_ShowString(2,4,"-");}
//	OLED_ShowNum(2, 5, adc_view, 4);
//	OLED_ShowString(2,2,"Y:");
	    
						
	
return adc_val;

    }
int Y1rece(){
	int adc_val=0;
//	int adc_view=0;
//	int flag=1;

	ADC_RegularChannelConfig(ADC1,ADC_Channel_0,1,ADC_SampleTime_55Cycles5);//Y1 connect PA0
	while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	adc_val =4096- ADC_GetConversionValue(ADC1);
//	if(adc_val>2009){adc_view=adc_val-2009;flag=1;}
//	else{adc_view=-(adc_val-2009);flag=0;}
//	if(flag==1){OLED_ShowString(3,4,"+");}
//	else{OLED_ShowString(3,4,"-");}
//	OLED_ShowNum(3, 5, adc_view, 4);
//	OLED_ShowString(3,2,"X:");
	
	
return adc_val;
}
int Y2rece(){
	int adc_val=0;
//	int adc_view=0;
//	int flag=1;

	ADC_RegularChannelConfig(ADC1,ADC_Channel_2,1,ADC_SampleTime_55Cycles5);//Y2 connect PA2
	while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	adc_val =4096- ADC_GetConversionValue(ADC1);
//	if(adc_val>2009){adc_view=adc_val-2009;flag=1;}
//	else{adc_view=-(adc_val-2009);flag=0;}
//	if(flag==1){OLED_ShowString(3,4,"+");}
//	else{OLED_ShowString(3,4,"-");}
//	OLED_ShowNum(3, 5, adc_view, 4);
//	OLED_ShowString(3,2,"X:");
	
	
return adc_val;
}
void clickinit(){
RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPD;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7|GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_10|GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure );
	
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_8|GPIO_Pin_4|GPIO_Pin_15;
	GPIO_Init(GPIOA,&GPIO_InitStructure );


}

	int  clickscan3(){
	int valu=0;
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_9)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_9)==1){
				valu=9;
				
			}
		}		
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==1){
				valu=10;
				
			}
		}		
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_8)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_8)==1){
				valu=11;
				
			}
		}
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_15)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_15)==1){
				valu=12;
				
			}
		}
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)==1){
				valu=13;
				
			}
		}
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==1){
				valu=14;
				
			}
		}
	return valu;
}


int  clickscan1(){
	int valu=0;
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_12)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_12)==1){
				valu=1;
				
			}
		}	
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_13)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_13)==1){
				valu=2;
			}
		}	
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14)==1){
				valu=3;
			}
		}
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_15)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_15)==1){
				valu=4;
			}
		}	
		
			
	return valu;
}

int  clickscan2(){
			int valu=0;
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_5)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_5)==1){
				valu=5;
			}
		}		
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_6)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_6)==1){
				valu=6;
			}
		}			
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_7)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_7)==1){
				valu=7;
			}
		}			
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_8)==1){
			Delay_ms(20);
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_8)==1){
				valu=8;
			}
		}	
				return valu;

}

void Send_XY(uint16_t x1, uint16_t y1,uint16_t x2,uint16_t y2, uint8_t b1,uint8_t b2,uint8_t b3)
{
    int n;
    n = sprintf((char *)&TxData[1], "%d,%d,%d,%d,%d,%d,%d\n", x1, y2, x2, y1, b1, b2, b3);
    if (n <= 0) return;
    if (n > NRF24L01_DATA_LEN - 1) n = NRF24L01_DATA_LEN - 1;  
    TxData[0] = (uint8_t)n;        
    NRF24L01_TxPacket(TxData);
}
		




int main(){
			int click1=0;	int click2=0;	int click3=0;	


			RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_ADC2|RCC_APB2Periph_ADC1|RCC_APB2Periph_GPIOB,ENABLE);
			clickinit();
			ADCinit();
	    NRF24L01_SPI_Init();
			NRF24L01_Init_TX();
			while(1){
				
					Delay_ms(20);
					click1=clickscan1();
					click2=clickscan2();
					click3=clickscan3();
					Send_XY(X1rece(),Y1rece(),X2rece(),Y2rece(),click1,click2,click3);
}


}
