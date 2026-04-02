/****************************************Copyright (c)****************************************************
**                               Guangzhou ZHIYUAN electronics Co.,LTD.
**                                     
**                                 http://www.embedtools.com
**
**--------------File Info---------------------------------------------------------------------------------
** File Name:           Mouse.Drive.h
** Last modified Date:  
** Last Version: 
** Description:         底层驱动程序头文件
** 
**--------------------------------------------------------------------------------------------------------
** Created By: 
** Created date: 
** Version: 
** Descriptions: 
**
**--------------------------------------------------------------------------------------------------------
** Modified by:
** Modified date:
** Version:
** Description:
**
*********************************************************************************************************/


#ifndef __Mouse_Drive_h
#define __Mouse_Drive_h


/*********************************************************************************************************
  包含头文件
*********************************************************************************************************/
#include "stm32f4xx.h"

#include "Micromouse.h"
#include "Mouse_Config.h"
#include "Mouse_Customer.h"

#ifndef __bool_true_false_are_defined
typedef unsigned char bool;
#define false 0
#define true 1
#define __bool_true_false_are_defined 1
#endif
/*********************************************************************************************************
  PA端口定义
*********************************************************************************************************/                                
#define __D2_1                GPIO_Pin_0                                   /*   电机 M2 PWMH      */
#define __D2_2                GPIO_Pin_1                                   /*   电机 M2 PWML      */
#define __D1_1                GPIO_Pin_2                                   /*   电机 M1 PWMH      */
#define __D1_2                GPIO_Pin_3                                   /*   电机 M1 PWML      */
#define __KEY                 GPIO_Pin_11                                  /* KEY键连接的端口 */
/*********************************************************************************************************
  PB端口定义

*//*********************************************************************************************************
  PC端口定义
*********************************************************************************************************/
#define __FRONT_R             GPIO_Pin_0                                  /*  前方右传感器输出的信号        */
#define __FRONTSIDE_R         GPIO_Pin_2                                  /*  45右传感器输出的信号      */
#define __RIGHTSIDE           GPIO_Pin_1                                  /*  右方传感器输出的信号        */
#define __START               GPIO_Pin_0                                  /* START键连接的端口 */
/*********************************************************************************************************
  PD端口定义
*********************************************************************************************************/

/*********************************************************************************************************
  PE端口定义
*********************************************************************************************************/
#define __DIR1                GPIO_Pin_2                                   /*  编码器 电机 M1 A相      */
#define __DIR2                GPIO_Pin_3                                   /*  编码器 电机 M2 A相      */

#define __FRONT_L             GPIO_Pin_15                                  /*  前方左传感器输出的信号        */
#define __FRONTSIDE_L         GPIO_Pin_13                                  /*  45左传感器输出的信号      */
#define __LEFTSIDE            GPIO_Pin_14                                  /*  左方传感器输出的信号        */
/*********************************************************************************************************
  常量宏定义--传感器
*********************************************************************************************************/
#define __LEFT              0                                           /*  左方传感器                  */
#define __FRONTL            1                                           /*  左前方传感器                */
#define __FRONT             2                                           /*  前方传感器                  */
#define __FRONTR            3                                           /*  右前方传感器                */
#define __RIGHT             4                                           /*  右方传感器                  */


/*********************************************************************************************************
  常量宏定义--电脑鼠状态
*********************************************************************************************************/
#define __STOP              0                                           /*  电脑鼠停止                  */
#define __GOAHEAD           1                                           /*  电脑鼠前进                  */
#define __GOAHEAD_45        2                                           /*  电脑鼠45度后前进            */
#define __TURNLEFT          3                                           /*  电脑鼠向左转                */
#define __TURNRIGHT         4                                           /*  电脑鼠向右转                */
#define __TURNBACK          5                                           /*  电脑鼠向后转                */
#define __TURNLEFTY         7                                           /*  电脑鼠向左转                */
#define __TURNRIGHTY        8                                           /*  电脑鼠向右转                */
#define __GOBACK            9
#define __TURNRIGHT_45      10                                         /*  电脑鼠向右转 */
#define __TURNLEFT_45       11 
#define __RUN45       12 
#define __RUN90VL       13 
#define __RUN90VR       14 
#define __AFTER          15
#define __SPURT45  16
/*********************************************************************************************************
  常量宏定义--电机加减速度
*********************************************************************************************************/
#define __SPEEDUP         0                                           /*  电机加速                    */
#define __SPEEDDOWN       1                                           /*  电机减速                */

/*********************************************************************************************************
  常量宏定义--电机状态   这些参数都在 SysTick_Handler 里面
*********************************************************************************************************/
#define __MOTORSTOP         0                                           /*  电机停止                    */
#define __WAITONESTEP       1                                           /*  电机暂停一步                */
#define __MOTORRUN          2                                           /*  电机运行                    */


/*********************************************************************************************************
  常量宏定义--电机运行方向
*********************************************************************************************************/
#define __MOTORGOAHEAD      0                                           /*  电机前进                    */
#define __MOTORGOBACK       1                                           /*  电机后退                    */
#define __MOTORGOSTOP       2                                           /*  电机反向制动                */

/*********************************************************************************************************
  常量宏定义--PID
*********************************************************************************************************/
#define __KP 5 //80  //比例 30
#define __KI 0.1    //积分 0.01
#define __KD 0           //微分

#define U_MAX 3000       //返回的最大值,是pwm的周期值  1400
#define U_MIN 0 
#define error_IMAX 10     //积分限幅 
#define Deadband 3        //速度PID，设置死区范围=======================

/*********************************************************************************************************
  结构体定义
*********************************************************************************************************/
struct __motor {
    int8_t     cState;                                                     /*  电机运行状态                */
    int8_t     cDir;                                                       /*  电机运行方向                */
    int8_t     cRealDir;                                                   /*  电机运行方向                */
    int32_t  uiPulse;                                                    /*  电机需要运行的脉冲          */
    int32_t  uiPulseCtr;                                                 /*  电机已运行的脉冲            */
    int16_t    sSpeed;                                                    /*  当前占空比                    */
};
typedef struct __motor __MOTOR;

struct __pid       //定义数法核心数据 
{ 
    //uint16_t _t usRef;     //速度PID，速度设定值 
    int16_t  usFeedBack;     //速度PID，速度反馈值//int16_t zzzzzzzzzzzzzzzzz
    uint16_t usEncoder_new;  //编码器
    uint16_t usEncoder_last; //编码器
    
    float sRef;        //速度设定值 
    float sFeedBack;   // 速度反馈值   int16_t zzzzzzzzzzzzzzzz
    float sPreError;   //速度PID，前一次，速度误差,,vi_Ref - vi_FeedBack 
    float sPreDerror;  //速度PID，前一次，速度误差之差，d_error-PreDerror; 
  
    float fKp;         //速度PID，Ka = Kp 
    float fKi;         //速度PID，Kb = Kp * ( T / Ti ) 
    float fKd;         //速度PID， 
       
    int16_t  iPreU;    //电机控制输出值      
};
typedef struct __pid __PID;





/*********************************************************************************************************
  常量宏定义
*********************************************************************************************************/
void voltageDetect(void);
void objectGoTo_CC (int8_t  cXdst, int8_t  cYdst);
uint8_t  keyCheck(void);
void AmouseInit(void);
void mazeSearch(void);                                                  /*  前进N格，搜索的转弯前脉冲  */
void AmouseTurnleft(void);                                               /*  向左转90度                  */
void AmouseTurnright(void);                                              /*  向右转90度                  */
void AmouseTurnback(void);                                               /*  向后转                      */
void AmouseTurnback_H(void);
void AmouseTurnback1(void);
void AmouseTurnleft_C(void);                                               /*  向左转90度                  */
void AmouseTurnright_C(void);                                              /*  向右转90度                  */
void mouseGoahead_L(int8_t   cNBlock);                                       /*  前进N格,搜素返回的转弯前脉冲 */
void sensorDebug(void);                                                 /*  传感器调试                  */
void voltageDetect(void);
void voltageDetect1(void);
void AmouseTurnbackqi(void); 
//void mouseGoaheadhui(int8_t   cNBlock);                                       /*  前进N格                     */
//void mouseGoahead_Llow (int8_t   cNBlock);
void __UART0Init (void);
void SendChar(uint8_t  dat);
void SendStr(uint8_t  *s);
void mouseTurnback_Y(void);
void mouseTurnback_Y3(void);
void onestep(void);
void onestep1(void);
void onestep3(void);
static void __delay(uint32_t  uiD);
static void __rightMotorContr(void);
static void __leftMotorContr(void);
static void __mouseCoorUpdate(void);

void __irCheck(void);
void ZEROcorrect(void);
static void __wallCheck(void);                                          /*  墙壁检测                    */
static void __sensorInit(void);
static void __MotorIint(void);
static void __keyInit(void);
static void __sysTickInit(void);
void MouseInit(void);
void __mazeInfDebug (void);
void mouseTurnleft_L(void);                                               /*  向左转90度                  */
void mouseTurnright_L(void);                                              /*  向右转90度                  */
void mouseTurnlefthui(void);                                               /*  向左转90度                  */
void mouseTurnrighthui(void);
void objectGoTo_CHui(int8_t  cXdst, int8_t  cYdst);  
void objectGoTo1(int8_t   cXdst, int8_t   cYdst);
void mouseStop(void); 
void mouseGo(void);
void __keyIntDisable (void);
void mouseTurnback_C(void);                                               /*  向后转                      */
void mouseTurnback_Yqidian(void);
void mouseTurnback_C1(void);                                               /*  向后转                      */
void mouseTurnleft_KC(void);                                               /*  向左转90度                  */
void mouseTurnright_KC(void);                                              /*  向右转90度                  */
uint8_t  DenggaoCheck (void);
uint8_t  PulseCtrCheck (void);
void mouseTurnleft_Y(void);                                               /*  向左转90度                  */
void mouseTurnright_Y(void);                                              /*  向右转90度                  */
uint8_t  startCheck (void);
void GYRO_Z_Angle(void);
extern void mouseInit (void);
void AD_Init(void);
void test(void);

void testEncoder(void);
void run(void);
void AmouseGoahead (int8_t   cNBlock);




#endif

//静态函数声明写在这里，为了在c中找函数好找
float ADCmv(int AD);
/*脉冲测试函数*/
void testEncoder(void);
void  AmouseTurnleft(void);

/******DATA 函数声明******/
// 设置是否开机自动标定传感器数据
void setAutoSensorCalibrate(bool is_auto);
bool getAutoSensorCalibrate(void);

void PIDInit(void);
void low_Battrey_Warning(float Voltage);
/*********************************************************************************************************
  END FILE
*********************************************************************************************************/
