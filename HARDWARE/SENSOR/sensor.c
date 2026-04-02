#include "sensor.h"
#include "main.h"
WLMeter meter;
/*
  红外测距传感器初始化设置文件
*/
#define N 5 //????50?
#define M 6
vu16 AD_Value[N][M]; //????ADC????,??DMA?????
vu16 After_filter[M]; //?????????????

void ADC_init(void)
{		
		GPIO_InitTypeDef  GPIO_InitStructure;
		ADC_CommonInitTypeDef ADC_CommonInitStructure;
		ADC_InitTypeDef       ADC_InitStructure;
		DMA_InitTypeDef  DMA_InitStructure;

		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE); //使能GPIOA的时钟
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE); //使能GPIOB的时钟
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE); //使能GPIOC的时钟

		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2,ENABLE);//DMA1时钟使能

		//模拟口配置
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_5;//PC0,PC1 PC5
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;//模拟输入
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;//不带上下拉
		GPIO_Init(GPIOC, &GPIO_InitStructure);//初始化 


		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;//PB1
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;//模拟输入
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;//不带上下拉
		GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化 

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_4;//PA2,PA4
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;//模拟输入
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;//不带上下拉
		GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化 

		RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,ENABLE);	  //ADC1复位
		RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,DISABLE);	//复位结束	
	
	//DMA设置  
    //DMA通道配置  
    DMA_DeInit(DMA2_Stream0);  
    DMA_InitStructure.DMA_Channel = DMA_Channel_0;   
    //外设地址  
    DMA_InitStructure.DMA_PeripheralBaseAddr = ((u32)ADC1+0x4c);  //(uint32_t)(&ADC1->DR)
    //内存地址  
    DMA_InitStructure.DMA_Memory0BaseAddr =(u32)&AD_Value;  //DMA内存基地址  
    //dma传输方向  
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;  
    //设置DMA在传输时缓冲区的长度  
    DMA_InitStructure.DMA_BufferSize = 6*5;  //DMA通道的DMA缓存的大小	M*N
    //设置DMA的外设递增模式，一个外设  
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;  
    //设置DMA的内存递增模式  
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;  
    //外设数据字长  
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;  
    //内存数据字长  
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;  
    //设置DMA的传输模式  
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;  
    //设置DMA的优先级别  
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;  
      
    //指定如果FIFO模式或直接模式将用于指定的流:不使能FIFO模式    
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;      
    //指定了FIFO阈值水平  
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;          
    //指定的Burst转移配置内存传输   
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;         
    //指定的Burst转移配置外围转移  
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;   
      
    //配置DMA的通道           
    DMA_Init(DMA2_Stream0, &DMA_InitStructure); 
    //使能通道  
    DMA_Cmd(DMA2_Stream0, ENABLE);  	
	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE); //使能ADC1时钟
		RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,ENABLE);    

	//初始化ADC  
    ADC_DeInit();  

		ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;//独立模式
		ADC_CommonInitStructure.ADC_DMAAccessMode =  ADC_DMAAccessMode_Disabled; //DMA失能，//关闭DMA存取  
		ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;//预分频4分频。ADCCLK=PCLK2/4=84/4=21Mhz,ADC时钟最好不要超过36Mhz 	
    ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;  //两次采样间隔  
		ADC_CommonInit(&ADC_CommonInitStructure);//初始化
		
		ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;//12位模式
		ADC_InitStructure.ADC_ScanConvMode = ENABLE;//扫描模式	
		ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;//连续转换
		ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;//禁止触发检测 
		ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;//右对齐	
		ADC_InitStructure.ADC_NbrOfConversion = 6;//1个转换在规则序列中 也就是只转换规则序列1 
		ADC_Init(ADC1, &ADC_InitStructure);//ADC初始化
		
		//规则模式通道配置                /************** adc  0123   ：      0左前       1右前     2左    3右       ***************/
		ADC_RegularChannelConfig(ADC1,ADC_Channel_10,1, ADC_SampleTime_56Cycles);     //  DETECT3 左前 C0 ch10
		ADC_RegularChannelConfig(ADC1,ADC_Channel_15,2, ADC_SampleTime_56Cycles);     //  DETECT4 右前 C5 ch15
		ADC_RegularChannelConfig(ADC1,ADC_Channel_11,3, ADC_SampleTime_56Cycles);     //  DETECT2 左   C1 ch11
		ADC_RegularChannelConfig(ADC1,ADC_Channel_2, 4, ADC_SampleTime_56Cycles);     //  DETECT1 右   A2 ch2        
		ADC_RegularChannelConfig(ADC1,ADC_Channel_4, 5, ADC_SampleTime_56Cycles);     //  ROUT
		ADC_RegularChannelConfig(ADC1,ADC_Channel_9, 6, ADC_SampleTime_56Cycles);     //  BAT
		//使能ADC的DMA 
		ADC_DMARequestAfterLastTransferCmd(ADC1,ENABLE); //源数据变化时开启DMA传输
		ADC_DMACmd(ADC1,ENABLE);//使能ADC的DMA传输
		 
		//使能ADC1 
		ADC_Cmd(ADC1, ENABLE);//开启AD转换器	
		
		//开启ADC1的软件转换
		ADC_SoftwareStartConv(ADC1);
}

 



void IR_GPIO_Config(void)
{
		GPIO_InitTypeDef  GPIO_InitStructure;
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE); //使能GPIOA的时钟
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE); //使能GPIOC的时钟


		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_5 ;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
		GPIO_Init(GPIOA, &GPIO_InitStructure);

		GPIO_ResetBits(GPIOA,GPIO_Pin_3 | GPIO_Pin_5);

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_2 ;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP ;
		GPIO_Init(GPIOC, &GPIO_InitStructure);

		GPIO_ResetBits(GPIOC,GPIO_Pin_13 | GPIO_Pin_2);
     
}


GPIO_TypeDef * irPorts[4] = { GPIOC,       GPIOA,      GPIOC,      GPIOA };
u16             irPins[4] = { GPIO_Pin_13, GPIO_Pin_5, GPIO_Pin_2, GPIO_Pin_3};
/**************               左前         右前        左          右        *****************/
  /************** adc 0123： 0左前        1右前        2左         3右         ***************/
void __irSendFreq (int8_t   __cNumber)
{
    u8 ind = __cNumber-1;
    if(ind < 4)
        GPIO_SetBits(irPorts[ind], irPins[ind]);
}
void __irCLose (int8_t   __cNumber)
{
    u8 ind = __cNumber-1;
    if(ind < 4)
        GPIO_ResetBits(irPorts[ind], irPins[ind]);
}




void open_IR(void)
{
    __irSendFreq(1);
    __irSendFreq(2);
    __irSendFreq(3);
    __irSendFreq(4);
}

void close_IR(void)
{
    __irCLose(1);
    __irCLose(2);
    __irCLose(3);
    __irCLose(4);
}



void filter(void)
{
		int sum = 0;
		u8 count;
		uint8_t i = 0;
		for(i=0;i<M;i++)
		{
				for ( count=0;count<N;count++)
				{
						sum += AD_Value[count][i];
				}
				After_filter[i]=sum/N;
				sum=0;
		}
		meter.IR_adc[0] = After_filter[0];					//右上角
		meter.IR_adc[1] = After_filter[1];          //左上角
		meter.IR_adc[2] = After_filter[2];					//左下角
		meter.IR_adc[3] = After_filter[3];

				

		meter.Rout_adc = After_filter[4];
		
		meter.Bat_v =  After_filter[5];

}
		