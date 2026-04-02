/****************************************Copyright (c)****************************************************
**                               Guangzhou ZHIYUAN electronics Co.,LTD.
**                                     
**                                 http://www.embedtools.com
**
**--------------File Info---------------------------------------------------------------------------------
** File Name:           Maze.h
** Last modified Date: 
** Last Version: 
** Description:         电脑鼠顶层控制程序头文件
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


#ifndef __Maze_h
#define __Maze_h


/*********************************************************************************************************
  包含头文件
*********************************************************************************************************/

#include "Micromouse.h"
#include "Mouse_Config.h"
/*********************************************************************************************************
  常量宏定义 -- 定义电脑鼠的四种状态
*********************************************************************************************************/
#define  WAIT           0                                               /*  等待状态                    */
#define  START          1                                               /*  启动状态                    */
#define  MAZESEARCH     2                                               /*  搜寻状态                    */
#define  SPURT          3                                               /*  冲刺状态                    */
#define  RESTART        4                                               /*  重新启动状态                    */
#define  SPURTL         5                                               /*  冲刺状态                    */
#define  RESTARTL       6                                               /*  重新启动状态                    */
#define  SPURTLL         7                                               /*  冲刺状态                    */
#define  SPURT45         8 
#define  fastSPURT45         9
/*********************************************************************************************************
  申明需要使用的外部函数
*********************************************************************************************************/
extern void  mouseInit(void);                                           /*  底层驱动程序初始化          */

extern void  mazeSearch(void);                                          /*  迷宫搜索                    */
extern void  mouseTurnleft(void);                                       /*  向左转90度                  */
extern void  mouseTurnright(void);                                      /*  向右转90度                  */
extern void  mouseTurnback(void);                                       /*  向后转                      */
extern uint8_t keyCheck(void);                                            /*  检测按键                    */
extern void  sensorDebug(void);                                         /*  传感器调试                  */
extern void  mouseStop(void);
extern void  __keyIntDisable (void);
extern void  mouseGoahead_Llow (int8_t  cNBlock);
extern void __UART0Init (void);
extern void mouseTurnleft_C(void);                                               /*  向左转90度                  */
extern void mouseTurnright_C(void);                                              /*  向右转90度                  */
extern void mouseTurnback_Y(void);                                               /*  向后转                      */
extern uint8_t startCheck (void);
extern uint32_t read_fm24LC16(uint32_t *array,uint32_t address,uint32_t control,uint32_t len);
extern void PIDInit(void);
void floodMethodnew(int8_t cXdst, int8_t cYdst);
void cornerMethodgo(void);
void centralMethodnew(void);
void Sendmap(void);
void Diagonalway(unsigned char cXdst,unsigned char cYdst);
void objectGoTo45(uint8_t ucStep,uint8_t  cXdst, uint8_t  cYdst);
void objectGoTo45_fast(uint8_t ucStep,uint8_t  cXdst, uint8_t  cYdst);
void mouseSpurt_45(void);
void uart_sendchar(unsigned char ch);
/*********************************************************************************************************
  申明需要使用的外部变量
*********************************************************************************************************/
extern MAZECOOR GmcMouse;                                               /*  GmcMouse.x :电脑鼠横坐标    */
                                                                        /*  GmcMouse.y :电脑鼠纵坐标    */
                                                                        
extern uint8_t    GucMouseDir;                                            /*  电脑鼠的前进方向            */
extern uint8_t    GucMapBlock[MAZETYPE][MAZETYPE];                        /*  GucMapBlock[x][y]           */
                                                                         /*  x,横坐标;y,纵坐标;          */
                                                       /*  bit3~bit0分别代表左下右上   */
extern uint8_t    map;                                                                        /*  0:该方向无路，1:该方向有路  */
extern uint8_t    GucYiBaiBa;                   
extern uint8_t    GucDirTemp;
extern uint8_t    GucMapBlock1[MAZETYPE][MAZETYPE];  
extern uint8_t    GucMapBlock0[MAZETYPE][MAZETYPE];  /*存洪水时墙壁资料*/
extern uint8_t    GucMouseStart;
extern uint8_t    GucFrontJinju;
extern uint8_t    GucCrossroad;

extern uint16_t   GusFreq_F;  
extern uint16_t   GusFreq_FJ;      
extern uint16_t   GusFreq_X;      
extern uint16_t   GusFreq_LF;           
extern uint16_t   GusFreq_L;                
//红外的设定值，最后改成数组形式
extern uint16_t GusDistance_L_Near; //左红外近
extern uint16_t GusDistance_L_Mid;  //左红外中
extern uint16_t GusDistance_L_Far;  //左红外远
extern uint16_t GusDistance_R_Near; //右红外近
extern uint16_t GusDistance_R_Mid;  //右红外中
extern uint16_t GusDistance_R_Far;  //右红外近
extern uint16_t GusDistance_FL_Near;  //近距，用来判断停止 
extern uint16_t GusDistance_FR_Near;
extern uint16_t GusDistance_FL_Far;   //远距用来判断墙壁 
extern uint16_t GusDistance_FR_Far;
static void  mapStepEdit(int8_t  cX, int8_t  cY);
static void  mouseSpurt(void);
static void  objectGoTo(int8_t  cXdst, int8_t  cYdst);
static void  objectGoTo_hui(int8_t  cXdst, int8_t  cYdst);
static void  objectGoTo_liang(int8_t  cXdst, int8_t  cYdst);
static void  objectGoTo_L(int8_t  cXdst, int8_t  cYdst);
static uint8_t mazeBlockDataGet(uint8_t  ucDirTemp);
static void  rightMethod(void);
static void  leftMethod(void);
static void  frontRightMethod(void);
static void  frontLeftMethod(void);
static void  centralMethod(void);
static void  centralMethod1(void);
static void  centralMethod2(void);
void actiongenerate(void);

#endif
/*********************************************************************************************************
  END FILE
*********************************************************************************************************/
