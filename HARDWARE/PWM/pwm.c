#include "pwm.h"
#include "timer.h"


void fan_init(u16 arr,u16 psc)
{  
		GPIO_InitTypeDef GPIO_InitStructure;
		TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
		TIM_OCInitTypeDef  TIM_OCInitStructure;

		GPIO_PinAFConfig(GPIOB,GPIO_PinSource8,GPIO_AF_TIM4);
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);	//?????3??
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);  //??GPIO???AFIO????????


		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8; //TIM_CH2
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;			
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;	
		GPIO_Init(GPIOB, &GPIO_InitStructure);//???GPIO


		TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	 80K
		TIM_TimeBaseStructure.TIM_Prescaler =psc; //设置用来作为TIMx时钟频率除数的预分频值  不分频
		TIM_TimeBaseStructure.TIM_ClockDivision = 0; //设置时钟分割:TDTS = Tck_tim
		TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
		TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure); //根据TIM_TimeBaseInitStruct中指定的参数初始化TIMx的时间基数单位


		TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2; //选择定时器模式:TIM脉冲宽度调制模式2
		TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
		TIM_OCInitStructure.TIM_Pulse = 0; //设置待装入捕获比较寄存器的脉冲值
		TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性:TIM输出比较极性高
		TIM_OC3Init(TIM4, &TIM_OCInitStructure);  //根据TIM_OCInitStruct中指定的参数初始化外设TIMx

		TIM_CtrlPWMOutputs(TIM4,ENABLE);	//MOE 主输出使能	

		TIM_OC3PreloadConfig(TIM4, TIM_OCPreload_Enable);  //CH1预装载使能	 

		TIM_ARRPreloadConfig(TIM4, ENABLE); //使能TIMx在ARR上的预装载寄存器

		TIM_Cmd(TIM4, ENABLE);  //使能TIM1
	
}



void TIM6_Init(u16 prd,u16 psc)
{
		TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
		NVIC_InitTypeDef NVIC_InitStructure;
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6,ENABLE);  
		
		TIM_TimeBaseInitStructure.TIM_Period = prd; 		//??????
		TIM_TimeBaseInitStructure.TIM_Prescaler=psc;  		//?????
		TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up; //??????
		TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
		
		TIM_TimeBaseInit(TIM6,&TIM_TimeBaseInitStructure);
		
		NVIC_InitStructure.NVIC_IRQChannel=TIM6_DAC_IRQn; 
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x03; //?????1
		NVIC_InitStructure.NVIC_IRQChannelSubPriority=0x03; //????3
		NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
		NVIC_Init(&NVIC_InitStructure);
		
		TIM_ITConfig(TIM6,TIM_IT_Update,ENABLE); 
		TIM_Cmd(TIM6,ENABLE); 
}

u16 CCR2_Val = 500;
u16 CCR3_Val = 500;//???,???1000


void Motor12_Init(void)
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    
		TIM_BDTRInitTypeDef TIM_BDTRStructure; 
    TIM_OCInitTypeDef        TIM_OCInitStructure;
		GPIO_InitTypeDef GPIO_InitStructure;
	
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);


		GPIO_PinAFConfig(GPIOA,GPIO_PinSource8,GPIO_AF_TIM1);
		GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_TIM1);
		GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_TIM1);
		GPIO_PinAFConfig(GPIOA,GPIO_PinSource11,GPIO_AF_TIM1);


		GPIO_InitStructure.GPIO_Pin =GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_10|GPIO_Pin_11;         
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;        //????
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	//??100MHz
		GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;      //??????
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;        //??
		GPIO_Init(GPIOA,&GPIO_InitStructure);



     /* Time base configuration */
     TIM_TimeBaseStructure.TIM_Period = 2880-1; //????,??????,?????   ARR
     TIM_TimeBaseStructure.TIM_Prescaler = 0;//???????,Ftimer = 72M/(TIM_Prescaler+1) = 1ms PSC
     TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;//?????????
     TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;//??????
     TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);
     


  
  TIM_OCInitStructure.TIM_OCMode=TIM_OCMode_PWM1; 
  TIM_OCInitStructure.TIM_Pulse=0; 	//???:12500/25000*100%=50%  CCR的值
  TIM_OCInitStructure.TIM_OCPolarity=TIM_OCPolarity_Low;  // *****High     
  TIM_OCInitStructure.TIM_OutputState=TIM_OutputState_Enable; //????
  TIM_OCInitStructure.TIM_OCIdleState=TIM_OCIdleState_Set; // ****** Reset  
 
  // ??????
  TIM_OCInitStructure.TIM_OutputNState=TIM_OutputNState_Enable; //??????
  TIM_OCInitStructure.TIM_OCNPolarity=TIM_OCNPolarity_High;	// ????????
  TIM_OCInitStructure.TIM_OCNIdleState=TIM_OCNIdleState_Reset; //?????????
  
  TIM_OC1Init(TIM1, &TIM_OCInitStructure);  // OC1
  TIM_OC1PreloadConfig(TIM1,TIM_OCPreload_Enable);   //??

   TIM_OC2Init(TIM1, &TIM_OCInitStructure);  // OC1
  TIM_OC2PreloadConfig(TIM1,TIM_OCPreload_Enable);   //??
      
  TIM_OC3Init(TIM1, &TIM_OCInitStructure);  // OC1
  TIM_OC3PreloadConfig(TIM1,TIM_OCPreload_Enable);   //??

   TIM_OC4Init(TIM1, &TIM_OCInitStructure);  // OC1
  TIM_OC4PreloadConfig(TIM1,TIM_OCPreload_Enable);   //??

		TIM_SetCompare1(TIM1,0);
    TIM_SetCompare2(TIM1,0);
		TIM_SetCompare3(TIM1,0);
		TIM_SetCompare4(TIM1,0);

     TIM_ARRPreloadConfig(TIM1, ENABLE);//????? ENABLE ????,DISABLE ?????????
 
     /* TIM1 enable counter */
     TIM_Cmd(TIM1, ENABLE);//?????1
     
     TIM_CtrlPWMOutputs(TIM1, ENABLE);//??PWM????    
 }
