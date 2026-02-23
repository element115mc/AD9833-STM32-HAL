/*
* 项目名称：AD9833 HAL驱动库
* 创建人：element115mc(QQ:78039229)
* 授权发布：淘宝:荣洋电子商务商行（QQ:2456640595）
* 创建时间：2024/11/19 21：06
* 版本：V2.0
* 说明：
		1.使用HAL库
		2.默认使用SPI1通道
*优化内容：优化了SPI总线发送数据的方法，从位操作变成利用函数，有效提高了代码的易读性
********************************************
						数据线接线定义

STM32F103C8T6							AD9833
		PA4-------------------FSYNC
		PA5-------------------SCLK
		PA7-------------------SDATA
3.3V/+5V------------------VCC					//注：+5V供电在大部分情况下能稳定发生波形
		GND-------------------GND
********************************************

*/
#include "AD9833.h"
#include "spi.h"
#include <stdio.h>
#include <stdint.h>
/*--------------------------------驱动函数-------------------------------------------------------------*/
/*
*********************************************************************************************************
*	函 数 名: AD9833_Write
*	功能说明: 向SPI总线发送16个bit数据
*	形    参: TxData : 数据
*	返 回 值: 无
* 公 开 性：私有函数（Private）
*********************************************************************************************************
*/
void AD9833_Write(uint16_t TxData)
{
	uint8_t useDMA,yes=1,no=0;

	useDMA=no;//决定是否使用DMA发送，yes则使用，默认no不使用

	uint8_t txCache[2];//创建发送缓存
/*数据拆分*/
	txCache[0]=(TxData >> 8) & 0xFF;
	txCache[1]=TxData & 0xFF;
/*发送前准备*/
	HAL_GPIO_WritePin(FSYNC_GPIO_Port,FSYNC_Pin,GPIO_PIN_SET);
	HAL_Delay(1);
	HAL_GPIO_WritePin(FSYNC_GPIO_Port,FSYNC_Pin,GPIO_PIN_RESET);
	HAL_Delay(1);

/*发送模式选择，若DMA模式工作异常请选择普通模式*/
	if (useDMA==no)
		{
			HAL_SPI_Transmit(&hspi1,txCache,sizeof(txCache),HAL_MAX_DELAY);//普通模式发送数据
			HAL_Delay(1);
		}
	else
		{
			HAL_SPI_Transmit_DMA(&hspi1,txCache,sizeof(txCache));//DMA模式发送，若工作异常请使用普通模式
			HAL_Delay(1);
		}

	HAL_GPIO_WritePin(FSYNC_GPIO_Port,FSYNC_Pin,GPIO_PIN_SET);
}




/*
*********************************************************************************************************
*	函 数 名: AD9833_WaveSeting
*	功能说明: 向SPI总线发送16个bit数据
*	形    参: 1.Freq: 频率值, 0.1 hz - 12Mhz
						2.Freq_SFR: 0 或 1
						3.WaveMode: TRI_WAVE(三角波),SIN_WAVE(正弦波),SQU_WAVE(方波)
						4.Phase : 波形的初相位
*	返 回 值: 无
* 公 开 性：公有函数（Public）
*********************************************************************************************************
*/
void AD9833_WaveSeting(double Freq,unsigned int Freq_SFR,unsigned int WaveMode,unsigned int Phase )
{
		int frequence_LSB,frequence_MSB,Phs_data;
		double   frequence_mid,frequence_DATA;
		long int frequence_hex;

		/*********************************计算频率的16进制值***********************************/
		frequence_mid=268435456/25;//适合25M晶振
		//如果时钟频率不为25MHZ，修改该处的频率值，单位MHz ，AD9833最大支持25MHz
		frequence_DATA=Freq;
		frequence_DATA=frequence_DATA/1000000;
		frequence_DATA=frequence_DATA*frequence_mid;
		frequence_hex=frequence_DATA;  //这个frequence_hex的值是32位的一个很大的数字，需要拆分成两个14位进行处理；
		frequence_LSB=frequence_hex; //frequence_hex低16位送给frequence_LSB
		frequence_LSB=frequence_LSB&0x3fff;//去除最高两位，16位数换去掉高位后变成了14位
		frequence_MSB=frequence_hex>>14; //frequence_hex高16位送给frequence_HSB
		frequence_MSB=frequence_MSB&0x3fff;//去除最高两位，16位数换去掉高位后变成了14位
		Phs_data=Phase|0xC000;	//相位值
		AD9833_Write(0x0100); //复位AD9833,即RESET位为1
		AD9833_Write(0x2100); //选择数据一次写入，B28位和RESET位为1

		if(Freq_SFR==0)				  //把数据设置到设置频率寄存器0
		{
		 	frequence_LSB=frequence_LSB|0x4000;
		 	frequence_MSB=frequence_MSB|0x4000;
			 //使用频率寄存器0输出波形
			AD9833_Write(frequence_LSB); //L14，选择频率寄存器0的低14位数据输入
			AD9833_Write(frequence_MSB); //H14 频率寄存器的高14位数据输入
			AD9833_Write(Phs_data);	//设置相位
			//AD9833_Write(0x2000); /**设置FSELECT位为0，芯片进入工作状态,频率寄存器0输出波形**/
	    }
		if(Freq_SFR==1)				//把数据设置到设置频率寄存器1
		{
			 frequence_LSB=frequence_LSB|0x8000;
			 frequence_MSB=frequence_MSB|0x8000;
			//使用频率寄存器1输出波形
			AD9833_Write(frequence_LSB); //L14，选择频率寄存器1的低14位输入
			AD9833_Write(frequence_MSB); //H14 频率寄存器1为
			AD9833_Write(Phs_data);	//设置相位
			//AD9833_Write(0x2800); /**设置FSELECT位为0，设置FSELECT位为1，即使用频率寄存器1的值，芯片进入工作状态,频率寄存器1输出波形**/
		}

		if(WaveMode==TRI_WAVE) //输出三角波波形
		 	AD9833_Write(0x2002); 
		if(WaveMode==SQU_WAVE)	//输出方波波形
			AD9833_Write(0x2028); 
		if(WaveMode==SIN_WAVE)	//输出正弦波形
			AD9833_Write(0x2000);
}