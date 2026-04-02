#include "main.h"
#include "mouse_persist.h"

extern volatile float AD_Value[6];
extern __PID  __GmSPID;
extern uint8_t    GucGoHead;
extern uint8_t    GucGoHead1; 
uint8_t    GucXStart                           = 0;                /*  起点横坐标                  */
uint8_t    GucYStart                           = 0;                /*  起点纵坐标                  */
uint8_t    GucXGoal0                           = XDST0;            /*  终点X坐标，有两个值         */
uint8_t    GucXGoal1                           = XDST1;
uint8_t    GucYGoal0                           = YDST0;            /*  终点Y坐标，有两个值         */
uint8_t    GucYGoal1                           = YDST1;
static uint8_t    GucMouseTask                        = WAIT;             /*  状态机，初始状态为等待      */
static uint8_t    GucMapStep[MAZETYPE][MAZETYPE]      = {0xff};           /*  保存各坐标的等高值          */
static uint8_t    GucMapStep1[MAZETYPE][MAZETYPE]     = {0xff};
static MAZECOOR GmcStack[MAZETYPE * MAZETYPE]       = {0};              /*  在mapStepEdit()中作堆栈使用 */
static MAZECOOR GmcStack1[MAZETYPE * MAZETYPE]      = {0};
MAZECOOR GmcCrossway[MAZETYPE * MAZETYPE]    = {0};              /*  Main()中暂存未走过支路坐标  */
uint8_t Rece=0;
unsigned char 	MapDiagonalway[16][16]={0xff};
unsigned char   DiagonalwayCount=0;
extern uint8_t GoHead45_flag;
uint8_t turn45_flag=0;
unsigned char	DiagonalwayAction[255]={0};
unsigned char actionsequence[500]={0};
static uint8_t    GucMouseTurn                        =0;
uint8_t ffff=0;
 uint8_t LT90L= 1;
 uint8_t RT90L= 2;
 uint8_t LV90L= 3;
 uint8_t RV90L= 4;
 uint8_t LT45L= 5;
 uint8_t RT45L =6;
 uint8_t LV45L =7;
 uint8_t RV45L =8;
 uint8_t LT135L= 9;
 uint8_t RT135L= 10;
 uint8_t LV135L =11;
 uint8_t RV135L= 12;
 uint8_t L180L  =13;
 uint8_t R180L  =14;
 uint8_t STRAIGHT90L= 15;        //常规直道 标志位
 uint8_t STRAIGHT45L =16;        //45度直道 标志位
 uint8_t hh=0;
 uint8_t zongdianx;
 uint8_t zongdiany;
uint8_t led_flag;

uint8_t              GucMapBlock5[MAZETYPE][MAZETYPE] = {0};                /*  GucMapBlock[x][y]           */
uint8_t              GucMapBlock8[MAZETYPE][MAZETYPE] = {0};                /*  接收来自发送方的迷宫信息       */


extern float MouseCar_V;
extern  uint8_t              GucMapBlock[MAZETYPE][MAZETYPE];                /*  GucMapBlock[x][y]           */
                                                                           /*  x,横坐标;y,纵坐标;      

/*********************************************************************************************************
** Function name:       mapStepEdit
** Descriptions:        制作以目标点为起点的等高图
** input parameters:    uiX:    目的地横坐标
**                      uiY:    目的地纵坐标
** output parameters:   GucMapStep[][]:  各坐标上的等高值
** Returned value:      无
*********************************************************************************************************/
void mapStepEdit (int8_t  cX, int8_t  cY)
{
    uint8_t n         = 0;                                                /*  GmcStack[]下标              */
    uint8_t ucStep    = 1;                                                /*  等高值                      */
    uint8_t ucStat    = 0;                                                /*  统计可前进的方向数          */
    uint8_t i,j;
    
    GmcStack[n].cX  = cX;                                               /*  起点X值入栈                 */
    GmcStack[n].cY  = cY;                                               /*  起点Y值入栈                 */
    n++;
    /*
     *  初始化各坐标等高值
     */
    for (i = 0; i < MAZETYPE; i++) 
    {
        for (j = 0; j < MAZETYPE; j++) 
		{
            GucMapStep[i][j] = 0xff;
        }
    }
    /*
     *  制作等高图，直到堆栈中所有数据处理完毕
     */
    while (n) 
    {
        GucMapStep[cX][cY] = ucStep++;                                  /*  填入等高值                  */

        /*
         *  对当前坐标格里可前进的方向统计
         */
        ucStat = 0;
        if ((GucMapBlock[cX][cY] & 0x01) &&                             /*  前方有路     存储墙壁信息不变，此为存储墙壁信息               */
            (GucMapStep[cX][cY + 1] > (ucStep))) {                      /*  前方等高值大于计划设定值 ，此为存储等高值   */
            ucStat++;                                                   /*  可前进方向数加1             */
        }
        if ((GucMapBlock[cX][cY] & 0x02) &&                             /*  右方有路                    */
            (GucMapStep[cX + 1][cY] > (ucStep))) {                      /*  右方等高值大于计划设定值    */
            ucStat++;                                                   /*  可前进方向数加1             */
        }
        if ((GucMapBlock[cX][cY] & 0x04) &&
            (GucMapStep[cX][cY - 1] > (ucStep))) {
            ucStat++;                                                   /*  可前进方向数加1             */
        }
        if ((GucMapBlock[cX][cY] & 0x08) &&
            (GucMapStep[cX - 1][cY] > (ucStep))) {
            ucStat++;                                                   /*  可前进方向数加1             */
        }
        /*
         *  没有可前进的方向，则跳转到最近保存的分支点
         *  否则任选一可前进方向前进
         */
        if (ucStat == 0)
		{
            n--;
            cX = GmcStack[n].cX;
            cY = GmcStack[n].cY;
            ucStep = GucMapStep[cX][cY];
        } 
        else
        {
            if (ucStat > 1) 
            {                                           /*  有多个可前进方向，保存坐标  */
                GmcStack[n].cX = cX;                                    /*  横坐标X值入栈               */
                GmcStack[n].cY = cY;                                    /*  纵坐标Y值入栈               */
                n++;
            }
            /*
             *  任意选择一条可前进的方向前进
             */
            if ((GucMapBlock[cX][cY] & 0x01) &&                         /*  上方有路                    */
                (GucMapStep[cX][cY + 1] > (ucStep))) 
            {                  /*  上方等高值大于计划设定值    */
                cY++;                                                   /*  修改坐标                    */
                continue;
            }
            if ((GucMapBlock[cX][cY] & 0x02) &&                         /*  右方有路                    */
                (GucMapStep[cX + 1][cY] > (ucStep))) 
            {                  /*  右方等高值大于计划设定值    */
                cX++;                                                   /*  修改坐标                    */
                continue;
            }

            if ((GucMapBlock[cX][cY] & 0x04) &&                         /*  下方有路                    */
                (GucMapStep[cX][cY - 1] > (ucStep))) 
            {                  /*  下方等高值大于计划设定值    */
                cY--;                                                   /*  修改坐标                    */
                continue;
            }
            if ((GucMapBlock[cX][cY] & 0x08) &&                         /*  左方有路                    */
                (GucMapStep[cX - 1][cY] > (ucStep))) 
            {                  /*  左方等高值大于计划设定值    */
                cX--;                                                   /*  修改坐标                    */
                continue;
            }
        }
    }
}

void mapStepEdithong (int8_t  cX, int8_t  cY)
{
    uint8_t n         = 0;                                                /*  GmcStack[]下标              */
    uint8_t ucStep    = 1;                                                /*  等高值                      */
    uint8_t ucStat    = 0;                                                /*  统计可前进的方向数          */
    uint8_t x = 1;
    uint8_t i,j;
    
    GmcStack1[n].cX  = cX;                                               /*  起点X值入栈                 */
    GmcStack1[n].cY  = cY;                                               /*  起点Y值入栈                 */
    n++;
    /*
     *  初始化各坐标等高值
     */
    for (i = 0; i < MAZETYPE; i++) {
        for (j = 0; j < MAZETYPE; j++) {
            GucMapStep1[i][j] = 0xff;
        }
    }
    //mouseStop();
    /*
     *  制作等高图，直到堆栈中所有数据处理完毕
     */
    while (n) 
    {
        if(x)
        {
            if(DenggaoCheck() == true)
            {
                if(GucFrontJinju)
                {
                    mouseStop();
                    x=0;
                }
            }
        }
        GucMapStep1[cX][cY] = ucStep++;                                  /*  填入等高值                  */

        /*
         *  对当前坐标格里可前进的方向统计
         *  可前进的定义是说所前进方向的步数值比当前坐标上的值大2以上
         */
        ucStat = 0;
        if ((GucMapBlock1[cX][cY] & 0x01) &&                             /*  前方有路                    */
            (GucMapStep1[cX][cY + 1] > (ucStep)))                        /*  前方等高值大于计划设定值    */
        {                      
            ucStat++;                                                    /*  可前进方向数加1             */
        }
        if ((GucMapBlock1[cX][cY] & 0x02) &&                             /*  右方有路                    */
            (GucMapStep1[cX + 1][cY] > (ucStep)))                        /*  右方等高值大于计划设定值    */
        {                      
            ucStat++;                                                    /*  可前进方向数加1             */
        }
        if ((GucMapBlock1[cX][cY] & 0x04) &&
            (GucMapStep1[cX][cY - 1] > (ucStep))) 
        {
            ucStat++;                                                   /*  可前进方向数加1             */
        }
        if ((GucMapBlock1[cX][cY] & 0x08) &&
            (GucMapStep1[cX - 1][cY] > (ucStep))) 
        {
            ucStat++;                                                   /*  可前进方向数加1             */
        }
        /*
         *  没有可前进的方向，则跳转到最近保存的分支点
         *  否则任选一可前进方向前进
         */
        if (ucStat == 0)
        {
            n--;
            cX = GmcStack1[n].cX;
            cY = GmcStack1[n].cY;
            ucStep = GucMapStep1[cX][cY];
        } 
        else 
        {
            if (ucStat > 1)                                              /*  有多个可前进方向，保存坐标  */
            {                                           
                GmcStack1[n].cX = cX;                                    /*  横坐标X值入栈               */
                GmcStack1[n].cY = cY;                                    /*  纵坐标Y值入栈               */
                n++;
            }
            /*
             *  任意选择一条可前进的方向前进
             */
            if ((GucMapBlock1[cX][cY] & 0x01) &&                         /*  上方有路                    */
                (GucMapStep1[cX][cY + 1] > (ucStep)))                    /*  上方等高值大于计划设定值    */
            {                  
                cY++;                                                    /*  修改坐标                    */
                continue;
            }
            if ((GucMapBlock1[cX][cY] & 0x02) &&                         /*  右方有路                    */
                (GucMapStep1[cX + 1][cY] > (ucStep)))                    /*  右方等高值大于计划设定值    */
            {                   
                cX++;                                                    /*  修改坐标                    */
                continue;
            }
            if ((GucMapBlock1[cX][cY] & 0x04) &&                         /*  下方有路                    */
                (GucMapStep1[cX][cY - 1] > (ucStep)))                    /*  下方等高值大于计划设定值    */
            {                  
                cY--;                                                    /*  修改坐标                    */
                continue;
            }
            if ((GucMapBlock1[cX][cY] & 0x08) &&                         /*  左方有路                    */
                (GucMapStep1[cX - 1][cY] > (ucStep)))                    /*  左方等高值大于计划设定值    */
            {                  
                cX--;                                                    /*  修改坐标                    */
                continue;
            }
        }
    }
    GucMouseTurn =1;
}

void mouseSpurt (void)
{
    uint8_t ucTemp = 0xff;
    int8_t cXdst = 0,cYdst = 0;
    /*
     *  对终点的四个坐标分别制作等高图
     *  取离起点最近的一个点作为目标点
     */
    if (GucMapBlock[GucXGoal0][GucYGoal0] & 0x0c) {                     /*  判断该终点坐标是否有出口    */
        mapStepEdit(GucXGoal0,GucYGoal0);                               /*  制作等高图                  */
        if (ucTemp > GucMapStep[GucXStart][GucYStart]) {                /*  保存离起点最近的坐标        */
            cXdst  = GucXGoal0;
            cYdst  = GucYGoal0;
            ucTemp = GucMapStep[GucXStart][GucYStart];
        }
    }
    if (GucMapBlock[GucXGoal0][GucYGoal1] & 0x09) {                     /*  判断该终点坐标是否有出口    */
        mapStepEdit(GucXGoal0,GucYGoal1);                               /*  制作等高图                  */
        if (ucTemp > GucMapStep[GucXStart][GucYStart]) {                /*  保存离起点最近的坐标        */
            cXdst  = GucXGoal0;
            cYdst  = GucYGoal1;
            ucTemp = GucMapStep[GucXStart][GucYStart];
        }
    }
    if (GucMapBlock[GucXGoal1][GucYGoal0] & 0x06) {                     /*  判断该终点坐标是否有出口    */
        mapStepEdit(GucXGoal1,GucYGoal0);                               /*  制作等高图                  */
        if (ucTemp > GucMapStep[GucXStart][GucYStart]) {                /*  保存离起点最近的坐标        */
            cXdst  = GucXGoal1;
            cYdst  = GucYGoal0;
            ucTemp = GucMapStep[GucXStart][GucYStart];
        }
    }
    if (GucMapBlock[GucXGoal1][GucYGoal1] & 0x03) {                     /*  判断该终点坐标是否有出口    */
        mapStepEdit(GucXGoal1,GucYGoal1);                               /*  制作等高图                  */
        if (ucTemp > GucMapStep[GucXStart][GucYStart]) {                /*  保存离起点最近的坐标        */
            cXdst  = GucXGoal1;
            cYdst  = GucYGoal1;
            ucTemp = GucMapStep[GucXStart][GucYStart];
        }
    }
    
    objectGoTo1(cXdst,cYdst);                                            /*  运行到指定目标点            */
    
}

void objectGoTo1(int8_t  cXdst, int8_t  cYdst)
{
    uint8_t ucStep = 1;
    int8_t  cNBlock = 0, cDirTemp;
    int8_t cX,cY;
    GucCrossroad=0;
    cX = GmcMouse.cX;
    cY = GmcMouse.cY;
    mapStepEdit(cXdst,cYdst);                                           /*  制作等高图                  */
    
    /*
     *  根据等高值向目标点运动，直到达到目的地
     */
    while ((cX != cXdst) || (cY != cYdst))
    {
        
        ucStep = GucMapStep[cX][cY];
        /*
         *  任选一个等高值比当前自身等高值小的方向前进
         */
        if ((GucMapBlock[cX][cY] & 0x01) &&                             /*  上方有路                    */
            (GucMapStep[cX][cY + 1] < ucStep)) {                        /*  上方等高值较小              */
            cDirTemp = UP;                                              /*  记录方向                    */
            if (cDirTemp == GucMouseDir) {                              /*  优先选择不需要转弯的方向    */
                cNBlock++;                                              /*  前进一个方格                */
                cY++;
                if((GucMapBlock[cX][cY] & 0x0f)==0x0f)
                  GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x02) &&                             /*  右方有路                    */
            (GucMapStep[cX + 1][cY] < ucStep)) {                        /*  右方等高值较小              */
            cDirTemp = RIGHT;                                           /*  记录方向                    */
            if (cDirTemp == GucMouseDir) {                              /*  优先选择不需要转弯的方向    */
                cNBlock++;                                              /*  前进一个方格                */
                cX++;
                if((GucMapBlock[cX][cY] & 0x0f)==0x0f)
                  GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x04) &&                             /*  下方有路                    */
            (GucMapStep[cX][cY - 1] < ucStep)) {                        /*  下方等高值较小              */
            cDirTemp = DOWN;                                            /*  记录方向                    */
            if (cDirTemp == GucMouseDir) {                              /*  优先选择不需要转弯的方向    */
                cNBlock++;                                              /*  前进一个方格                */
                cY--;
                if((GucMapBlock[cX][cY] & 0x0f)==0x0f)
                  GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x08) &&                             /*  左方有路                    */
            (GucMapStep[cX - 1][cY] < ucStep)) {                        /*  左方等高值较小              */
            cDirTemp = LEFT;                                            /*  记录方向                    */
            if (cDirTemp == GucMouseDir) {                              /*  优先选择不需要转弯的方向    */
                cNBlock++;                                              /*  前进一个方格                */
                cX--;
                if((GucMapBlock[cX][cY] & 0x0f)==0x0f)
                  GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        
        cDirTemp = (cDirTemp + 8 - GucMouseDir)%8;                      /*  计算方向偏移量              */
        GucDirTemp = cDirTemp;
        if (cNBlock) {
          if((GucCrossroad <= 1)&&(cNBlock>1))
              mouseGoahead_L(cNBlock);                                      /*  前进cNBlock步               */
          else{
            mouseGoahead_L(cNBlock);
            GucCrossroad = 0;
          }
        }
        cNBlock = 0;  
        /*  任务清零                    */
        
       //控制电脑鼠转弯
       switch (cDirTemp) {

        case 2:
            AmouseTurnright_C();
            break;

        case 4:
            AmouseTurnback();
            break;

        case 6:
            AmouseTurnleft_C();
            break;

        default:
            break;
        }
        GmcMouse.cX=cX;
        GmcMouse.cY=cY;
    }
    /*
     *  判断任务是否完成，否则继续前进
     */
    
	if (cNBlock) 
	{
	  if((GucCrossroad <= 1)&&(cNBlock>1))
	    mouseGoahead_L(cNBlock);      /*  前进cNBlock步     */
	  else{
	    mouseGoahead_L(cNBlock);
	    GucCrossroad = 0;
	  }
	  GmcMouse.cX=cX;
	  GmcMouse.cY=cY;
	}
}

void mouseSpurt_C(void)
{
    uint8_t ucTemp = 0xff;
    int8_t cXdst = 0,cYdst = 0;
    //  对终点的四个坐标分别制作等高图
    //  取离起点最近的一个点作为目标点
    if (GucMapBlock[GucXGoal0][GucYGoal0] & 0x0c)                       /*  判断该终点坐标是否有出口    */
    {                     
        mapStepEdit(GucXGoal0,GucYGoal0);                               /*  制作等高图                  */
        if (ucTemp > GucMapStep[GucXStart][GucYStart])                  /*  保存离起点最近的坐标        */
        {                
            cXdst  = GucXGoal0;
            cYdst  = GucYGoal0;
            ucTemp = GucMapStep[GucXStart][GucYStart];
        }
    }
    if (GucMapBlock[GucXGoal0][GucYGoal1] & 0x09)                       /*  判断该终点坐标是否有出口    */
    {                     
        mapStepEdit(GucXGoal0,GucYGoal1);                               /*  制作等高图                  */
        if (ucTemp > GucMapStep[GucXStart][GucYStart])                  /*  保存离起点最近的坐标        */
        {                
            cXdst  = GucXGoal0;
            cYdst  = GucYGoal1;
            ucTemp = GucMapStep[GucXStart][GucYStart];
        }
    }
    if (GucMapBlock[GucXGoal1][GucYGoal0] & 0x06)                       /*  判断该终点坐标是否有出口    */
    {                     
        mapStepEdit(GucXGoal1,GucYGoal0);                               /*  制作等高图                  */
        if (ucTemp > GucMapStep[GucXStart][GucYStart])                  /*  保存离起点最近的坐标        */
        {                
            cXdst  = GucXGoal1;
            cYdst  = GucYGoal0;
            ucTemp = GucMapStep[GucXStart][GucYStart];
        }
    }
    if (GucMapBlock[GucXGoal1][GucYGoal1] & 0x03)                       /*  判断该终点坐标是否有出口    */
    {                     
        mapStepEdit(GucXGoal1,GucYGoal1);                               /*  制作等高图                  */
        if (ucTemp > GucMapStep[GucXStart][GucYStart])                  /*  保存离起点最近的坐标        */
        {                
            cXdst  = GucXGoal1;
            cYdst  = GucYGoal1;
            ucTemp = GucMapStep[GucXStart][GucYStart];
        }
    }

    objectGoTo1(cXdst,cYdst);
}



void mouseSpurtbucang() 
{
   GmcMouse.cX=zongdianx;
  GmcMouse.cY=zongdiany;
 //  GmcMouse.cX=7;
 //  GmcMouse.cY=8;
   GucXStart= 0;              
   GucYStart= 0; 
}
int8_t lingshix,lingshiy=0;
uint8_t lingshixyflag=1;

extern uint8_t final;
void objectGoTo_Hui(int8_t cXdst, int8_t cYdst)//if的顺序可以修改，第一个if放返回起始点概率最大的方向
{
    uint8_t ucStep = 1;
    int8_t  cNBlock = 0, cDirTemp;
    int8_t  cX,cY;
    GucCrossroad = 0;
    cX = GmcMouse.cX;
    cY = GmcMouse.cY;
    mapStepEdit(cXdst, cYdst);                                           /*  制作等高图                  */
    
    while ((cX != cXdst) || (cY != cYdst)) 
    {
        ucStep = GucMapStep[cX][cY];
        if ((GucMapBlock[cX][cY] & 0x01) &&                             /*  上方有路                    */
            (GucMapStep[cX][cY + 1] < ucStep))                          /*  上方等高值较小              */
        {                        
            cDirTemp = UP;                                              /*  记录方向                    */
            if (cDirTemp == GucMouseDir)                                /*  优先选择不需要转弯的方向    */
            {                              
                cNBlock++;                                              /*  前进一个方格                */
                cY++;
                if((GucMapBlock[cX][cY] & 0x0f) == 0x0f)
                    GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x02) &&                             /*  右方有路                    */
            (GucMapStep[cX + 1][cY] < ucStep))                          /*  右方等高值较小              */
        {                        
            cDirTemp = RIGHT;                                           /*  记录方向                    */
            if (cDirTemp == GucMouseDir)                                /*  优先选择不需要转弯的方向    */
            {                             
                cNBlock++;                                              /*  前进一个方格                */
                cX++;
                if((GucMapBlock[cX][cY] & 0x0f) == 0x0f)
                    GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x04) &&                             /*  下方有路                    */
            (GucMapStep[cX][cY - 1] < ucStep))                          /*  下方等高值较小              */
        {                        
            cDirTemp = DOWN;                                            /*  记录方向                    */
            if (cDirTemp == GucMouseDir)                                /*  优先选择不需要转弯的方向    */
            {                              
                cNBlock++;                                              /*  前进一个方格                */
                cY--;
                if((GucMapBlock[cX][cY] & 0x0f) == 0x0f)
                    GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x08) &&                             /*  左方有路                    */
            (GucMapStep[cX - 1][cY] < ucStep))                          /*  左方等高值较小              */
        {                        
            cDirTemp = LEFT;                                            /*  记录方向                    */
            if (cDirTemp == GucMouseDir)                                /*  优先选择不需要转弯的方向    */
            {                              
                cNBlock++;                                              /*  前进一个方格                */
                cX--;
                if((GucMapBlock[cX][cY] & 0x0f) == 0x0f)
                    GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        cDirTemp = (cDirTemp + 8 - GucMouseDir)%8;                      /*  计算方向偏移量              */
        GucDirTemp = cDirTemp;
        if (cNBlock) 
        {
            mouseGoahead(cNBlock);                                      /*  前进cNBlock步               */
        }        
        cNBlock = 0;  
        /*  任务清零                    */
        
       switch (cDirTemp) 
       {
           case 1:    
      //         AmouseTurnright_Hui();
               break;

           case 2:
               AmouseTurnback();
               break;

           case 3:
     //          AmouseTurnleft_Hui();
               break;

           default:
               break;
        }
        GmcMouse.cX=cX;
        GmcMouse.cY=cY;
    }
    
    if (cNBlock) 
    {
            mouseGoahead(cNBlock);                                  //    前进cNBlock步      
       
        GmcMouse.cX=cX;
        GmcMouse.cY=cY;
    }
}

/*********************************************************************************************************
** Function name:       mazeBlockDataGet
** Descriptions:        根据电脑鼠的相对方向，取出该方向上迷宫格的墙壁资料
** input parameters:    ucDir: 电脑鼠的相对方向
** output parameters:   无
** Returned value:      GucMapBlock[cX][cY] : 墙壁资料
*********************************************************************************************************/
uint8_t mazeBlockDataGet (uint8_t  ucDirTemp)
{
    int8_t cX = 0,cY = 0;
    
    /*
     *  把电脑鼠的相对方向转换为绝对方向
     */
    switch (ucDirTemp) {

    case MOUSEFRONT:
        ucDirTemp = GucMouseDir;
        break;

    case MOUSELEFT:
        ucDirTemp = (GucMouseDir + 6) % 8;
        break;

    case MOUSERIGHT:
        ucDirTemp = (GucMouseDir + 2) % 8;
        break;

    default:
        break;
    }
    
    /*
     *  根据绝对方向计算该方向上相邻格的坐标
     */
    switch (ucDirTemp) {

    case 0:
        cX = GmcMouse.cX;
        cY = GmcMouse.cY + 1;
        break;
        
    case 2:
        cX = GmcMouse.cX + 1;
        cY = GmcMouse.cY;
        break;
        
    case 4:
        cX = GmcMouse.cX;
        cY = GmcMouse.cY - 1;
        break;
        
    case 6:
        cX = GmcMouse.cX - 1;
        cY = GmcMouse.cY;
        break;
        
    default:
        break;
    }
    
    return(GucMapBlock0[cX][cY]);                                        /*  返回迷宫格上的资料          */
}
/*********************************************************************************************************
** Function name:       rightMethod
** Descriptions:        右手法则，优先向右前进
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void rightMethod (void)
{
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_R) &&         /*  电脑鼠的右边有路            */
        (mazeBlockDataGet(MOUSERIGHT) == 0x00)) {                       /*  电脑鼠的右边没有走过        */
        AmouseTurnright();                                               /*  电脑鼠右转                  */
        //mouseStop();while(1);
        return;
    }
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_F) &&         /*  电脑鼠的前方有路            */
        (mazeBlockDataGet(MOUSEFRONT) == 0x00)) {                       /*  电脑鼠的前方没有走过        */
        return;                                                         /*  电脑鼠不用转弯              */
    }
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_L) &&         /*  电脑鼠的左边有路            */
        (mazeBlockDataGet(MOUSELEFT ) == 0x00)) {                       /*  电脑鼠的左边没有走过        */
        AmouseTurnleft();                                                /*  电脑鼠左转                  */
        return;
    }
}
/*********************************************************************************************************
** Function name:       leftMethod
** Descriptions:        左手法则，优先向左运动
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void leftMethod (void)
{
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_L) &&         /*  电脑鼠的左边有路            */
        (mazeBlockDataGet(MOUSELEFT ) == 0x00)) {                       /*  电脑鼠的左边没有走过        */
        AmouseTurnleft();                                                /*  电脑鼠左转                  */
        return;
    }
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_F) &&         /*  电脑鼠的前方有路            */
        (mazeBlockDataGet(MOUSEFRONT) == 0x00)) {                       /*  电脑鼠的前方没有走过        */
        return;                                                         /*  电脑鼠不用转弯              */
    }
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_R) &&         /*  电脑鼠的右边有路            */
        (mazeBlockDataGet(MOUSERIGHT) == 0x00)) {                       /*  电脑鼠的右边没有走过        */
        AmouseTurnright();                                               /*  电脑鼠右转                  */
        return;
    }
}
/*********************************************************************************************************
** Function name:       frontRightMethod
** Descriptions:        中右法则，优先向前运行，其次向右
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void frontRightMethod (void)
 {
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_F) &&         /*  电脑鼠的前方有路            */
        (mazeBlockDataGet(MOUSEFRONT) == 0x00)) {                       /*  电脑鼠的前方没有走过        */
        
        return;                                                         /*  电脑鼠不用转弯              */
    }
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_R) &&         /*  电脑鼠的右边有路            */
        (mazeBlockDataGet(MOUSERIGHT) == 0x00)) {                       /*  电脑鼠的右边没有走过        */
        AmouseTurnright();                                               /*  电脑鼠右转                  */
        return;
    }
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_L) &&         /*  电脑鼠的左边有路            */
        (mazeBlockDataGet(MOUSELEFT ) == 0x00)) {                       /*  电脑鼠的左边没有走过        */
        AmouseTurnleft();                                                /*  电脑鼠左转                  */
        return;
    }
}
/*********************************************************************************************************
** Function name:       frontLeftMethod
** Descriptions:        中左法则，优先向前运行，其次向左
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void frontLeftMethod (void)
{
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_F) &&         /*  电脑鼠的前方有路            */
        (mazeBlockDataGet(MOUSEFRONT) == 0x00)) {                       /*  电脑鼠的前方没有走过        */
        return;                                                         /*  电脑鼠不用转弯              */
    }
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_L) &&         /*  电脑鼠的左边有路            */
        (mazeBlockDataGet(MOUSELEFT ) == 0x00)) {                       /*  电脑鼠的左边没有走过        */
        AmouseTurnleft();                                                /*  电脑鼠左转                  */
        return;
    }
    if ((GucMapBlock[GmcMouse.cX][GmcMouse.cY] & MOUSEWAY_R) &&         /*  电脑鼠的右边有路            */
        (mazeBlockDataGet(MOUSERIGHT) == 0x00)) {                       /*  电脑鼠的右边没有走过        */
        AmouseTurnright();                                               /*  电脑鼠右转                  */
        return;
    }
}

/*********************************************************************************************************
** Function name:       centralMethod
** Descriptions:        中心法则，根据电脑鼠目前在迷宫中所处的位置觉定使用何种搜索法则
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void centralMethod (void)
{
    if (GmcMouse.cX & 0x08) {
        if (GmcMouse.cY & 0x08) {

            /*
             *  此时电脑鼠在迷宫的右上角
             */ 
            switch (GucMouseDir) {
                
            case UP:                                                    /*  当前电脑鼠向上              */
                leftMethod();                                           /*  左手法则                    */
                break;

            case RIGHT:                                                 /*  当前电脑鼠向右              */
                rightMethod();                                          /*  右手法则                    */
                break;

            case DOWN:                                                  /*  当前电脑鼠向下              */
                frontRightMethod();                                     /*  中右法则                    */
                break;

            case LEFT:                                                  /*  当前电脑鼠向左              */
                frontLeftMethod();                                      /*  中左法则                    */
                break;

            default:
                break;
            }
        } else {

            /*
             *  此时电脑鼠在迷宫的右下角
             */    
            switch (GucMouseDir) {
                
            case UP:                                                    /*  当前电脑鼠向上              */
                frontLeftMethod();                                      /*  中左法则                    */
                break;

            case RIGHT:                                                 /*  当前电脑鼠向右              */
                leftMethod();                                           /*  左手法则                    */
                break;

            case DOWN:                                                  /*  当前电脑鼠向下              */
                rightMethod();                                          /*  右手法则                    */
                break;

            case LEFT:                                                  /*  当前电脑鼠向左              */
                frontRightMethod();                                     /*  中右法则                    */
                break;

            default:
                break;
            }
        }
    } else {
        if (GmcMouse.cY & 0x08) {

            /*
             *  此时电脑鼠在迷宫的左上角
             */    
            switch (GucMouseDir) {
                
            case UP:                                                    /*  当前电脑鼠向上              */
                rightMethod();                                          /*  右手法则                    */
                break;

            case RIGHT:                                                 /*  当前电脑鼠向右              */
                frontRightMethod();                                     /*  中右法则                    */
                break;

            case DOWN:                                                  /*  当前电脑鼠向下              */
                frontLeftMethod();                                      /*  中左法则                    */
                break;

            case LEFT:                                                  /*  当前电脑鼠向左              */
                leftMethod();                                           /*  左手法则                    */
                break;

            default:
                break;
            }
        } else {

            /*
             *  此时电脑鼠在迷宫的左下角
             */    
            switch (GucMouseDir) {
                
            case UP:                                                    /*  当前电脑鼠向上              */
                frontRightMethod();                                     /*  中右法则                    */
                break;

            case RIGHT:                                                 /*  当前电脑鼠向右              */
                frontLeftMethod();                                      /*  中左法则                    */
                break;

            case DOWN:                                                  /*  当前电脑鼠向下              */
                leftMethod();                                           /*  左手法则                    */
                break;

            case LEFT:                                                  /*  当前电脑鼠向左              */
                rightMethod();                                          /*  右手法则                    */
                break;

            default:
                break;
            }
        }
    }
}
/*********************************************************************************************************
** Function name:       crosswayCheck
** Descriptions:        统计某坐标存在还未走过的支路数
** input parameters:    ucX，需要检测点的横坐标
**                      ucY，需要检测点的纵坐标
** output parameters:   无
** Returned value:      ucCt，未走过的支路数
*********************************************************************************************************/
uint8_t crosswayCheck (int8_t  cX, int8_t  cY)
{
    uint8_t ucCt = 0;
    if ((GucMapBlock[cX][cY] & 0x01) &&                                 /*  绝对方向，迷宫上方有路      */
        (GucMapBlock0[cX][cY + 1]) == 0x00) {                            /*  绝对方向，迷宫上方未走过    */
        ucCt++;                                                         /*  可前进方向数加1             */
    }
    if ((GucMapBlock[cX][cY] & 0x02) &&                                 /*  绝对方向，迷宫右方有路      */
        (GucMapBlock0[cX + 1][cY]) == 0x00) {                            /*  绝对方向，迷宫右方没有走过  */
        ucCt++;                                                         /*  可前进方向数加1             */
    }
    if ((GucMapBlock[cX][cY] & 0x04) &&                                 /*  绝对方向，迷宫下方有路      */
        (GucMapBlock0[cX][cY - 1]) == 0x00) {                            /*  绝对方向，迷宫下方未走过    */
        ucCt++;                                                         /*  可前进方向数加1             */
    }
    if ((GucMapBlock[cX][cY] & 0x08) &&                                 /*  绝对方向，迷宫左方有路      */
        (GucMapBlock0[cX - 1][cY]) == 0x00) {                            /*  绝对方向，迷宫左方未走过    */
        ucCt++;                                                         /*  可前进方向数加1             */
    }
    return ucCt;
}
/*********************************************************************************************************
** Function name:       crosswayChoice
** Descriptions:        选择一条支路作为前进方向
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void crosswayChoice (void)
{
    switch (SEARCHMETHOD) {
        
    case RIGHTMETHOD:
        rightMethod();
        break;
    
    case LEFTMETHOD:
        leftMethod();
        break;
    
    case CENTRALMETHOD:
        centralMethod1();
        break;

    case FRONTRIGHTMETHOD:
        centralMethod2();
        break;

    case FRONTLEFTMETHOD:
        frontLeftMethod();
        break;
       

    default:
        break;
    }
}

void centralMethodnew(void)
{
    int m = 0,flag = 0;                                                /*  统计可前进的支路数          */
    static int ss=0;
    
    while(1)
    {
        if((((GmcMouse.cX==GucXGoal0)&&(GmcMouse.cY==GucYGoal0))|| 
           ((GmcMouse.cX==GucXGoal1)&&(GmcMouse.cY==GucYGoal1)) ||
           ((GmcMouse.cX==GucXGoal0)&&(GmcMouse.cY==GucYGoal1)) ||
           ((GmcMouse.cX==GucXGoal1)&&(GmcMouse.cY==GucYGoal0))))
        {
             goto End2;
        }
        m = crosswayCheck(GmcMouse.cX,GmcMouse.cY);
        if (m>0)                                                       /*  有可前进方向                */
        {  if(m>1){ ss++; if(ss=0){mouseStop();while(1);}};
            crosswayChoice();                                          /*  用右手法则搜索选择前进方向  */
            mazeSearch();
        }
        else if (m==0)
        {
            flag=1;      
            goto End2;
        }
        else;
      }
End2: if(flag)
          floodMethodnew(GucXGoal0, GucYGoal0);
      else;
}

void floodMethodnew(int8_t cXdst, int8_t cYdst)
{


    uint8_t flag = 0;
    uint8_t n = 0;
    uint8_t ucStep = 0;
    int8_t  cDirTemp;
    int8_t  cX,cY;
    int8_t  t=0;
    cX = GmcMouse.cX;
    cY = GmcMouse.cY;
 __GmSPID.sRef=50; 
    mapStepEdithong(cXdst,cYdst);    
    
    if(((cXdst!=GucXGoal0)&&(cXdst!=GucXGoal1))||
       ((cYdst!=GucYGoal0)&&(cYdst!=GucYGoal1)))             
    {           
        t=1;                                                         
    }
    while ((cX!=cXdst)||(cY!=cYdst)) 
    {
        if((((GmcMouse.cX==GucXGoal0)&&(GmcMouse.cY==GucYGoal0)) || 
            ((GmcMouse.cX==GucXGoal1)&&(GmcMouse.cY==GucYGoal1)) ||
            ((GmcMouse.cX==GucXGoal0)&&(GmcMouse.cY==GucYGoal1)) ||
            ((GmcMouse.cX==GucXGoal1)&&(GmcMouse.cY==GucYGoal0)))
            &&(t==0))
        { 
            cDirTemp=GucMouseDir;
            break;
        }
    
        n=0;
        ucStep = GucMapStep1[cX][cY]; 
        /*
         *  任选一个等高值比当前自身等高值小的方向前进
         */
        if ((GucMapBlock1[cX][cY] & 0x01) &&                             /*  上方有路                    */
            (GucMapStep1[cX][cY + 1] < ucStep)&&                         /*  上方等高值较小              */
            (GucMapBlock0[cX][cY + 1]> 0x00))
        {   
            cDirTemp = UP;
            n++;
            if (cDirTemp == GucMouseDir)                                 /*  优先选择不需要转弯的方向    */
            {                             
                goto T;                                     
            }
        }
        if ((GucMapBlock1[cX][cY] & 0x02) &&                             /*  右方有路                    */
            (GucMapStep1[cX + 1][cY] < ucStep)&&                         /*  右方等高值较小              */
            (GucMapBlock0[cX + 1][cY] >0x00)) 
        {   
            cDirTemp = RIGHT;
            n++;
            if (cDirTemp == GucMouseDir)                                 /*  优先选择不需要转弯的方向    */ 
            {                                         
                goto T; 
            }
        }
        if ((GucMapBlock1[cX][cY] & 0x04) &&                             /*  下方有路                    */
            (GucMapStep1[cX][cY - 1] < ucStep)&&                         /*  下方等高值较小              */
            (GucMapBlock0[cX][cY - 1]>0x00)) 
        {   
            cDirTemp = DOWN;
            n++;
            if (cDirTemp == GucMouseDir)                                 /*  优先选择不需要转弯的方向    */ 
            {                                           
                goto T; 
            }
        }
        if ((GucMapBlock1[cX][cY] & 0x08) &&                             /*  左方有路                    */
            (GucMapStep1[cX - 1][cY] < ucStep)&&                         /*  左方等高值较小              */
            (GucMapBlock0[cX - 1][cY]>0x00)) 
        {
            cDirTemp = LEFT;
            n++;
            if (cDirTemp == GucMouseDir)                                 /*  优先选择不需要转弯的方向    */
            {                              
                goto T;                
            }
        }      
        if(n==0)
        {
            flag=1;
            goto End1;
        }
        cDirTemp = (cDirTemp + 8 - GucMouseDir)%8;                       /*  计算方向偏移量              */
           
        switch (cDirTemp) 
        {

        case 2:
          if(GucMouseTurn){
            if(DenggaoCheck ()== false){
               while(PulseCtrCheck ()== false);
               mouseStop();
               AmouseTurnright_Y();
            }
            GucMouseTurn =0;
          }
          else
            AmouseTurnright();
           cX = GmcMouse.cX;
           cY = GmcMouse.cY;
             break;
         case 4:
            GucMouseTurn =0;
            AmouseTurnback_H();
            cX = GmcMouse.cX;
            cY = GmcMouse.cY;
         
            break;

        case 6:
          if(GucMouseTurn){
            if(DenggaoCheck ()== false){
               while(PulseCtrCheck ()== false);
               mouseStop();
               AmouseTurnleft_Y();
            }
            GucMouseTurn =0;
          }
          else
            
            AmouseTurnleft();
            cX = GmcMouse.cX;
            cY = GmcMouse.cY;
            break;

        default:
            break;
        }
    
T:   mazeSearch();
     cX = GmcMouse.cX;
     cY = GmcMouse.cY;
      
    }

End1: if(flag)
        centralMethodnew();
      else;
}

void centralMethod1 (void)
{
    if (GmcMouse.cX & 0x08) {
        if (GmcMouse.cY & 0x08) {

            /*
             *  此时电脑鼠在迷宫的右上角
             */ 
	if(((GmcMouse.cX==8)&&(GmcMouse.cY==9))||((GmcMouse.cX==9)&&(GmcMouse.cY==8))){
            if((GmcMouse.cX==8)&&(GmcMouse.cY==9)){
               switch(GucMouseDir){
                case UP:
		frontLeftMethod();
		break;
								
		case RIGHT:
		 rightMethod();
		break;
								
		case DOWN:
               frontRightMethod();
		break;
								
		case LEFT:
		leftMethod();
		break;
								
		default:
		break;
  }
 }
 else{
		switch(GucMouseDir){
                case UP:
			 leftMethod();
		 break;
		 
		 case RIGHT:
			 rightMethod();
		 break;
		 
		 case DOWN:
			 rightMethod();
		 break;
		 
		 case LEFT:
			 frontLeftMethod();
		 break;
		 
		 default:
			 break;
  }
 }
}
else{
            switch (GucMouseDir) {
                
            case UP:                                                    /*  当前电脑鼠向上              */
                leftMethod();                                           /*  左手法则                    */
                break;

            case RIGHT:                                                 /*  当前电脑鼠向右              */
                rightMethod();                                          /*  右手法则                    */
                break;

            case DOWN:                                                  /*  当前电脑鼠向下              */
		if(GmcMouse.cX<=GmcMouse.cY)
                frontRightMethod();                                     /*  中右法则                    */
		else
		rightMethod();
                break;

            case LEFT:                                                  /*  当前电脑鼠向左              */
		 if(GmcMouse.cX>=GmcMouse.cY)
                frontLeftMethod();                                      /*  中左法则                    */
                   
		 else
		 leftMethod();
                  
                break;

            default:
                break;
            }
        }
			}
				else {

            /*
             *  此时电脑鼠在迷宫的右下角
             */ 
       if(((GmcMouse.cX==8)&&(GmcMouse.cY==6))||(GmcMouse.cX==9)&&(GmcMouse.cY==7)){
	if((GmcMouse.cX==8)&&(GmcMouse.cY==6)){
	switch(GucMouseDir){
	case UP:
	frontLeftMethod();
	break;
							
	case RIGHT:
	leftMethod();
	break;
							
	case DOWN:
	frontRightMethod();
	break;
							
	case LEFT:
	rightMethod();
	break;
							
	default:
	break;
      }
    }
		else{
     switch(GucMouseDir){
			 
      case UP:
      leftMethod();
     break;
			
	case RIGHT:
	frontLeftMethod();
	break;
			
	case DOWN:
	frontRightMethod();
	break;
			
	case LEFT:
	frontRightMethod();
	break;
			
	default:
	break;
    }
   }
  }else{					
            switch (GucMouseDir) {
                
            case UP:                                                    /*  当前电脑鼠向上              */
		 if(GmcMouse.cX-7<=8-GmcMouse.cY)
                frontLeftMethod();                                      /*  中左法则                    */
		 else
		  leftMethod();
                break;

            case RIGHT:                                                 /*  当前电脑鼠向右              */
                leftMethod();                                           /*  左手法则                    */
                break;
                
            case DOWN:                                                  /*  当前电脑鼠向下              */
                rightMethod();                                          /*  右手法则                    */
                break;

            case LEFT:                                                  /*  当前电脑鼠向左              */
		if(GmcMouse.cX-7>=8-GmcMouse.cY)
                frontRightMethod();                                     /*  中右法则                    */
		 else
		  rightMethod();
                break;

            default:
                break;
            }
        }
    } 
	}else {
        if (GmcMouse.cY & 0x08) {

            /*
             *  此时电脑鼠在迷宫的左上角
             */ 
         if(((GmcMouse.cX==6)&&(GmcMouse.cY==8))||((GmcMouse.cX==7)&&(GmcMouse.cY==9))){
		if((GmcMouse.cX==6)&&(GmcMouse.cY==8)){
     switch(GucMouseDir){
			case UP:
				rightMethod();
			break;
			
			case RIGHT:
				frontRightMethod();
			break;
			
			case DOWN:
				leftMethod();
			break;
			
			case LEFT:
				frontLeftMethod();
			break;
			
			default:
				break;
   }
  }
	else{
    switch(GucMouseDir){
     case UP:
			 frontRightMethod();
		 break;
		 
		 case RIGHT:
			 rightMethod();
		 break;
		 
		 case DOWN:
			 frontLeftMethod();
		 break;
		 
		 case LEFT:
			 leftMethod();
		 break;
		 
		 default:
			 break;
   }
  }
}
else{
            switch (GucMouseDir) {
                
            case UP:                                                    /*  当前电脑鼠向上              */
                rightMethod();                                          /*  右手法则                    */
                break;

            case RIGHT:                                                 /*  当前电脑鼠向右              */
              if(8-GmcMouse.cX>=GmcMouse.cY-7)
                frontRightMethod();                                     /*  中右法则                    */
		else
		 rightMethod();
                break;

            case DOWN:                                                  /*  当前电脑鼠向下              */
		 if(8-GmcMouse.cX<=GmcMouse.cY-7)
                frontLeftMethod();                                      /*  中左法则                    */
		 else
		 leftMethod();
                break;

            case LEFT:                                                  /*  当前电脑鼠向左              */
                leftMethod();                                           /*  左手法则                    */
                break;

            default:
                break;
            }
					}
        } else {

            /*
             *  此时电脑鼠在迷宫的左下角
             */
    if(((GmcMouse.cX==6)&&(GmcMouse.cY==7))||((GmcMouse.cX==7)&&(GmcMouse.cY==6))){
			if((GmcMouse.cX==6)&&(GmcMouse.cY==7)){
     switch(GucMouseDir){
        case UP:
       rightMethod();
	break;
				
	case RIGHT:
	  frontLeftMethod();
	break;
				
	case DOWN:
	leftMethod();
	break;
				
	case LEFT:
	rightMethod();
	break;
				
	default:
	break;
    }
  }
	else{
	switch(GucMouseDir){
	case UP:
	frontRightMethod();
	break;
			
	case RIGHT:
	leftMethod();
	break;
			
	case DOWN:
	frontLeftMethod();
	break;
			
	case LEFT:
	rightMethod();
	break;
			
	default:
	break;
   }
  }
 }
else{ 
            switch (GucMouseDir) {
                
            case UP:                                                    /*  当前电脑鼠向上              */
		if(GmcMouse.cX>=GmcMouse.cY)
                rightMethod();                                     /*  中右法则                    */
		else
		 rightMethod();
                break;

            case RIGHT:                                                 /*  当前电脑鼠向右              */
		if(GmcMouse.cX<=GmcMouse.cY)
                frontLeftMethod();                                      /*  中左法则                    */
		else
		 leftMethod();
                break;

            case DOWN:                                                  /*  当前电脑鼠向下              */
                leftMethod();                                           /*  左手法则                    */
                break;

            case LEFT:                                                  /*  当前电脑鼠向左              */
                rightMethod();                                          /*  右手法则                    */
                break;

            default:
                break;
            }
        }
			}
    }
}
void centralMethod2 (void)    //对角线中心右侧起步算法
{
    if (GmcMouse.cX & 0x08) {            //00001000
        if (GmcMouse.cY & 0x08) {

            /*
             *  右上
             */ 
	if(((GmcMouse.cX==8)&&(GmcMouse.cY==9))||((GmcMouse.cX==9)&&(GmcMouse.cY==8))){
            if((GmcMouse.cX==8)&&(GmcMouse.cY==9)){
               switch(GucMouseDir){
                case UP:
		frontLeftMethod();
		break;
								
		case RIGHT:
		 rightMethod();
		break;
								
		case DOWN:
               frontRightMethod();
		break;
								
		case LEFT:
		leftMethod();
		break;
								
		default:
		break;
  }
 }
 else{                                   
		switch(GucMouseDir){
                case UP:
			 leftMethod();
		 break;
		 
		 case RIGHT:
			 rightMethod();
		 break;
		 
		 case DOWN:
			 rightMethod();
		 break;
		 
		 case LEFT:
			 frontLeftMethod();
		 break;
		 
		 default:
			 break;
  }
 }
}
else{
            switch (GucMouseDir) {
                
            case UP:                                                    /*  ???????              */
                leftMethod();                                           /*  ????                    */
                break;

            case RIGHT:                                                 /*  ???????              */
                rightMethod();                                          /*  ????                    */
                break;

            case DOWN:                                                  /*  ???????              */
		if(GmcMouse.cX<=GmcMouse.cY)
                frontRightMethod();                                     /*  ????                    */
		else
		rightMethod();
                break;

            case LEFT:                                                  /*  ???????              */
		 if(GmcMouse.cX>=GmcMouse.cY)
                frontLeftMethod();                                      /*  ????                    */
		 else
		 leftMethod();
                break;

            default:
                break;
            }
        }
			}
				else {

            /*
             *  右下
             */ 
 	if(((GmcMouse.cX==8)&&(GmcMouse.cY==6))||((GmcMouse.cX==9)&&(GmcMouse.cY==7))){
	if((GmcMouse.cX==8)&&(GmcMouse.cY==6)){
	switch(GucMouseDir){
	case UP:
	frontLeftMethod();
	break;
							
	case RIGHT:
	leftMethod();
	break;
							
	case DOWN:
	frontRightMethod();
	break;
							
	case LEFT:
	rightMethod();
	break;
							
	default:
	break;
      }
    }
		else{
     switch(GucMouseDir){
			 
      case UP:
      leftMethod();
     break;
			
	case RIGHT:
	frontLeftMethod();
	break;
			
	case DOWN:
	frontRightMethod();
	break;
			
	case LEFT:
	frontRightMethod();
	break;
			
	default:
	break;
    }
   }
  }else{					
            switch (GucMouseDir) {
                
            case UP:                                                    /*  ???????              */
               frontRightMethod();                                       /*  ????                    */
                break;
            case RIGHT:                                                 /*  ???????              */
                frontLeftMethod();
            //    leftMethod();                                           /*  ????                    */
                break;
                
            case DOWN:                                                  /*  ???????              */
          if(GmcMouse.cX<12)
           leftMethod();                                                 /*  ????                    */
            else 
             rightMethod();                                       /*  ????                    */
                break;

            case LEFT:                                                  /*  ???????              */
		        rightMethod();
                break;

            default:
                break;
            }
        }
    } 
	}else {
        if (GmcMouse.cY & 0x08) {

            /*
             *  左上
             */ 
         if(((GmcMouse.cX==6)&&(GmcMouse.cY==8))||((GmcMouse.cX==7)&&(GmcMouse.cY==9))){
		if((GmcMouse.cX==6)&&(GmcMouse.cY==8)){
     switch(GucMouseDir){
			case UP:
				rightMethod();
			break;
			
			case RIGHT:
				frontRightMethod();
			break;
			
			case DOWN:
				leftMethod();
			break;
			
			case LEFT:
				frontLeftMethod();
			break;
			
			default:
				break;
   }
  }
	else{
    switch(GucMouseDir){
     case UP:
			 frontRightMethod();
		 break;
		 
		 case RIGHT:
			 rightMethod();
		 break;
		 
		 case DOWN:
			 frontLeftMethod();
		 break;
		 
		 case LEFT:
			 leftMethod();
		 break;
		 
		 default:
			 break;
   }
  }
}
else{
            switch (GucMouseDir) {
                
            case UP:                                                    /*  ???????              */
                frontRightMethod();
              //  rightMethod();                                          /*  ????                    */
                break;

            case RIGHT:                                                 /*  ???????              */
                frontLeftMethod();                                     /*  ????                    */
                break;

            case DOWN:                                                  /*  ???????              */
            leftMethod();
                break;

            case LEFT:                                                  /*  ???????              */
          if(GmcMouse.cY<12)
          rightMethod();                                              /*  ????                    */
		 else
		 leftMethod();       
                break;

            default:
                break;
            }
					}
        } else {

            /*
             *  左下
             */
    if(((GmcMouse.cX==6)&&(GmcMouse.cY==7))||((GmcMouse.cX==7)&&(GmcMouse.cY==6))){
			if((GmcMouse.cX==6)&&(GmcMouse.cY==7)){
     switch(GucMouseDir){
        case UP:
       rightMethod();
	break;
				
	case RIGHT:
	  frontLeftMethod();
	break;
				
	case DOWN:
	leftMethod();
	break;
				
	case LEFT:
	rightMethod();
	break;
				
	default:
	break;
    }
  }
	else{
	switch(GucMouseDir){
	case UP:
	frontRightMethod();
	break;
			
	case RIGHT:
	leftMethod();
	break;
			
	case DOWN:
	frontLeftMethod();
	break;
			
	case LEFT:
	rightMethod();
	break;
			
	default:
	break;
   }
  }
 }
else{ 
            switch (GucMouseDir) {
                
            case UP:                                                    /*  ???????              */
                 rightMethod();     
                break;
            case RIGHT:                                                 /*  ???????              */
		frontRightMethod();
                break;

            case DOWN:                                                    /*  ???????              */
             frontLeftMethod();  
           // leftMethod(); 
                break;

            case LEFT:                                                  /*  ???????              */
         if(GmcMouse.cY<4)
            rightMethod();                                         /*  ????                    */
		 else
            leftMethod();                                          /*  ????                    */
                break;

            default:
                break;
            }
        }
			}
    }
}
/*********************************************************************************************************
** Function name:       goalwall
** Descriptions:       
** input parameters:    无
** output parameters:   无
** Returned value:     
*********************************************************************************************************/
void goalwall(void)
{
    static MazeMaps maps;

    memcpy(maps.observed, GucMapBlock0, sizeof(maps.observed));
    memcpy(maps.flood, GucMapBlock1, sizeof(maps.flood));

    maze_maps_seal_goal(&maps, GmcMouse.cX, GmcMouse.cY, GucMouseDir);

    memcpy(GucMapBlock0, maps.observed, sizeof(GucMapBlock0));
    memcpy(GucMapBlock1, maps.flood, sizeof(GucMapBlock1));
}

void floodwall(void)
{
    static MazeMaps maps;

    maze_maps_reset(&maps, MAZETYPE);

    memcpy(GucMapBlock, maps.search, sizeof(GucMapBlock));
    memcpy(GucMapBlock0, maps.observed, sizeof(GucMapBlock0));
    memcpy(GucMapBlock1, maps.flood, sizeof(GucMapBlock1));
}

void StartSave()
{
//    Test_Write(START_SAVE_ADDRESS,GucXStart);
}

void StartGet(void)
{
//  uint16_t start = 0;
// 
// // read_fm24LC16(&start,0x80,0xa1,1);
//  STMFLASH_Read(START_SAVE_ADDRESS,(unsigned int*)&start,1);
//  if(start == 15)
//  {
//    GucXStart   = MAZETYPE - 1;                             /*  修改电脑鼠起点的横坐标      */
//    GmcMouse.cX = MAZETYPE - 1; 
//  }
}

bool wallsave(void)
{
    return mouse_persist_save_map(GucMapBlock);
}


bool wallget(void)
{
    if (!mouse_persist_load_map(GucMapBlock))
    {
        floodwall();
        return false;
    }

    return true;
}
/******************************************************
函数名称：WallFusion
函数说明：将搜索过的迷宫信息和发送方迷宫信息进行融合
******************************************************/
void WallFusion(uint8_t (*ch1)[16],uint8_t (*ch2)[16],uint8_t len)   //墙壁信息融合
{
   uint8_t x,y,temp;
	for(x=0;x<=len;x++)
	{
		for(y=0;y<=len;y++)
		{
		  if(*(ch2[x]+y)>=0x10)    //接收车本身的迷宫格墙壁信息为空或探索信息不全
			{
				if(*(ch1[x]+y)>=0x10)
				{
				   *(ch2[x]+y)|= *(ch1[x]+y);
				}
				else
				{
		     	*(ch2[x]+y)=*(ch1[x]+y);
				}
			}
		}
	}
}

//void __ir_Get(void)
//{    
//      uint16_t    DIS1[10] = {0};
//      STMFLASH_Read(IR_SAVE_ADDRESS,(unsigned int*)DIS1,10);
//      delay_ms(10);
//      GusDistance_L_Near=DIS1[0];
//      GusDistance_R_Near=DIS1[1];
//      GusDistance_L_Mid=DIS1[2];
//      GusDistance_R_Mid=DIS1[3]; 
//      GusDistance_L_Far=DIS1[4];
//      GusDistance_R_Far=DIS1[5];
//      GusDistance_FL_Far=DIS1[6];
//      GusDistance_FR_Far=DIS1[7];
//      GusDistance_FL_Near=DIS1[8];
//      GusDistance_FR_Near=DIS1[9];
//}
void objectGoTo_liang(int8_t cXdst, int8_t cYdst)
{
    uint8_t ucStep = 1;
    int8_t  cNBlock = 0, cDirTemp;
    int8_t  cX,cY;
    GucCrossroad = 0;
    cX = GmcMouse.cX;
    cY = GmcMouse.cY;
    mapStepEdit(cXdst, cYdst);                                           /*  制作等高图                  */
    
    // 根据等高值向目标点运动，直到达到目的地
    while ((cX != cXdst) || (cY != cYdst)) 
    {
        ucStep = GucMapStep[cX][cY];
        // 任选一个等高值比当前自身等高值小的方向前进
        if ((GucMapBlock[cX][cY] & 0x01) &&                             /*  上方有路                    */
            (GucMapStep[cX][cY + 1] < ucStep))                          /*  上方等高值较小              */
        {                        
            cDirTemp = UP;                                              /*  记录方向                    */
            if (cDirTemp == GucMouseDir)                                /*  优先选择不需要转弯的方向    */
            {                              
                cNBlock++;                                              /*  前进一个方格                */
                cY++;
                if((GucMapBlock[cX][cY] & 0x0f) == 0x0f)
                    GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x02) &&                             /*  右方有路                    */
            (GucMapStep[cX + 1][cY] < ucStep))                          /*  右方等高值较小              */
        {                        
            cDirTemp = RIGHT;                                           /*  记录方向                    */
            if (cDirTemp == GucMouseDir)                                /*  优先选择不需要转弯的方向    */
            {                             
                cNBlock++;                                              /*  前进一个方格                */
                cX++;
                if((GucMapBlock[cX][cY] & 0x0f) == 0x0f)
                    GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x04) &&                             /*  下方有路                    */
            (GucMapStep[cX][cY - 1] < ucStep))                          /*  下方等高值较小              */
        {                        
            cDirTemp = DOWN;                                            /*  记录方向                    */
            if (cDirTemp == GucMouseDir)                                /*  优先选择不需要转弯的方向    */
            {                              
                cNBlock++;                                              /*  前进一个方格                */
                cY--;
                if((GucMapBlock[cX][cY] & 0x0f) == 0x0f)
                    GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        if ((GucMapBlock[cX][cY] & 0x08) &&                             /*  左方有路                    */
            (GucMapStep[cX - 1][cY] < ucStep))                          /*  左方等高值较小              */
        {                        
            cDirTemp = LEFT;                                            /*  记录方向                    */
            if (cDirTemp == GucMouseDir)                                /*  优先选择不需要转弯的方向    */
            {                              
                cNBlock++;                                              /*  前进一个方格                */
                cX--;
                if((GucMapBlock[cX][cY] & 0x0f) == 0x0f)
                    GucCrossroad++;
                continue;                                               /*  跳过本次循环                */
            }
        }
        cDirTemp = (cDirTemp + 8 - GucMouseDir)%8;                      /*  计算方向偏移量              */
        GucDirTemp = cDirTemp;
        if (cNBlock) 
        {
            if((GucCrossroad <= 1)&&(cNBlock >=1))
                mouseGoahead(cNBlock);                                      /*  前进cNBlock步               */
            else
            {
                mouseGoahead(cNBlock);
                GucCrossroad = 0;
            }                 
        }        
        cNBlock = 0;  
        /*  任务清零                    */
        
        //  控制电脑鼠转弯         
       switch (cDirTemp) 
       {
           case 1:    
               AmouseTurnright();
               //while(1);
               break;

           case 2:
               AmouseTurnback();
               break;

           case 3:
               AmouseTurnleft();
               //while(1);
               break;

           default:
               break;
        }
        GmcMouse.cX=cX;
        GmcMouse.cY=cY;
    }
    //  判断任务是否完成，否则继续前进
    
    if (cNBlock) 
    {
        if((GucCrossroad <= 1) && (cNBlock >= 1))
            mouseGoahead(cNBlock);                                     /*  前进cNBlock步               */
        else
        {
            mouseGoahead(cNBlock);
            GucCrossroad = 0;
        }
        GmcMouse.cX=cX;
        GmcMouse.cY=cY;
    }
}

uint8_t zijiaozheng0=0;
uint8_t usepiancha =0;
extern uint16_t  ucIRCheck[4];

int main(void)
{
    if(MOUSE_RESEASE)
    {
        return mouse_app_run_release_loop();
    }
    if (MOUSE_GPRO_DEBUG)
    {
        return main_gpro();
    }
    if (MOUSE_BLOCK_DEBUG)
    {
        return main_block();
    }
    if (MPU6050_DEBUG)
    {
        return main_MPU6050();
    }

    while (1)
    {
    }
}
#ifdef MOUSE_BLOCK_DEBUG

int main_block(void)
{
		uint8_t start=0;
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置系统中断优先级分组2
		delay_init(168);  //初始化延时函数
		usart3_init(9600); 
		IR_GPIO_Config();
		Motor12_Init();
		Encoder_Init_TIM2();
		Encoder_Init_TIM3();
		TIM_SetCompare1(TIM1,0);
    TIM_SetCompare2(TIM1,0);
		TIM_SetCompare3(TIM1,0);
		TIM_SetCompare4(TIM1,0);
		KEY_Init();
		ADC_init();
		//TIM6_Init(99,143);
    LED_Init();
		fan_init(3600,0);
		TIM_SetCompare3(TIM4,2000);
		PIDInit();
		open_IR();
    floodwall();
    setAutoSensorCalibrate(IS_AUTO_CALIBRATE_SENSOR);

    while (1) 
    {
        switch (GucMouseTask) 
        {                                         /*  状态机处理                  */     
            case WAIT:
            {
                sensorDebug();
                delay_ms(1);   
                      
                if (startCheck() == true) 
                {
                  start++;
                }
                
                if((start==1)&&GucGoHead)//按下开始按键，挡左侧红外  
                {
                    start=0;
                    GPIO_ResetBits(GPIOD,GPIO_Pin_9);
                    delay_ms(3000);
                    GucMouseTask = START;
                    delay_ms(10);
                    GPIO_SetBits(GPIOD,GPIO_Pin_9);
                }          
                break;
            }//wait status case end

            case START:      /*  判断电脑鼠起点的横坐标      */
            {
							  testEncoder();
							  break;
						}
						
						default:
							break;
		    }
    }
}
#endif
#ifdef MOUSE_GPRO_DEBUG
#ifdef MOUSE_IR_DEBUG

#endif
//mouse 转5圈，调整GYRO_SYSTEM_PARAM数值
int main_gpro(void)
{
		uint8_t start=0;
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置系统中断优先级分组2
		delay_init(168);  //初始化延时函数
		usart3_init(9600); 
		IR_GPIO_Config();
		Motor12_Init();
		Encoder_Init_TIM2();
		Encoder_Init_TIM3();
		TIM_SetCompare1(TIM1,0);
    TIM_SetCompare2(TIM1,0);
		TIM_SetCompare3(TIM1,0);
		TIM_SetCompare4(TIM1,0);
		KEY_Init();
		ADC_init();
		//TIM6_Init(99,143);
    LED_Init();
		fan_init(3600,0);
		TIM_SetCompare3(TIM4,2000);
		PIDInit();
		open_IR();
    floodwall();
    setAutoSensorCalibrate(IS_AUTO_CALIBRATE_SENSOR);

    while (1) 
    {
        switch (GucMouseTask) 
        {                                         /*  状态机处理                  */     
            case WAIT:
            {
                sensorDebug();
                delay_ms(1);   
                      
                if (startCheck() == true) 
                {
                  start++;
                }
                
                if((start==1)&&GucGoHead)//按下开始按键，挡左侧红外  
                {
                    start=0;
                    GPIO_ResetBits(GPIOB,GPIO_Pin_15);
                    delay_ms(3000);
                    GucMouseTask = START;
                    delay_ms(10);
                    GPIO_SetBits(GPIOB,GPIO_Pin_15);
                }          
                break;
            }//wait status case end

            case START:      /*  判断电脑鼠起点的横坐标      */
            {
							  mouseGproTest();
							  break;
						}
						
						default:
							break;
		    }
    }
}
#endif


#ifdef MPU6050_DEBUG

int main_MPU6050(void)
{
		uint8_t start=0;
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置系统中断优先级分组2
		delay_init(168);  //初始化延时函数
		usart3_init(9600); 
		IR_GPIO_Config();
		Motor12_Init();
		Encoder_Init_TIM2();
		Encoder_Init_TIM3();
		TIM_SetCompare1(TIM1,0);
    TIM_SetCompare2(TIM1,0);
		TIM_SetCompare3(TIM1,0);
		TIM_SetCompare4(TIM1,0);
		KEY_Init();
		ADC_init();
		//TIM6_Init(99,143);
	  IIC_Init();
	  MPU6050_Init();
    LED_Init();
		fan_init(3600,0);
		TIM_SetCompare3(TIM4,2000);
		PIDInit();
		open_IR();
    floodwall();
    setAutoSensorCalibrate(IS_AUTO_CALIBRATE_SENSOR);

    while (1) 
    {
			GetData(0x47);		
    }
}
#endif

























