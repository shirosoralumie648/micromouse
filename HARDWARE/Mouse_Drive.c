#include "main.h"

/***************************************Micromouse 变量定义*********************************************/
MAZECOOR          GmcMouse                        = {0,0};              /*  保存电脑鼠当前位置坐标      */
uint8_t              GucMouseDir                     = UP;                 /*  保存电脑鼠当前方向          */
uint8_t              GucMapBlock[MAZETYPE][MAZETYPE] = {0};                /*  GucMapBlock[x][y]           */
                                                                           /*  x,横坐标;y,纵坐标;          */
uint8_t              GucMapBlock0[MAZETYPE][MAZETYPE] = {0};               /*  中心算法         */
                                                                   /*  bit3~bit0分别代表左下右上   */
                                                                        /*  0:该方向无路，1:该方向有路  */
uint8_t              GucMapBlock1[MAZETYPE][MAZETYPE]= {0x0f};
uint8_t              GucMouseStart                    = 0;                 /* 电脑鼠启动        */
uint8_t              GucFrontJinju                    = 0;                 /* 前方红外近距在搜索时等高图制作中用   */
uint8_t              GucCrossroad                     = 0;                 /* 十字路口数，冲刺时用，若十字路口多降低最高冲刺速度   */
static uint32_t      GW;                                                       /*小车转动角度*/
static float piancha_r;
static __MOTOR  __GmLeft                          = {0, 0, 0, 0, 0, 0};    /*  定义并初始化左电机状态      */
static __MOTOR  __GmRight                         = {0, 0, 0, 0, 0, 0};    /*  定义并初始化右电机状态      */
static __PID    __GmLPID;                                                 /*  定义左电机PID      */
static __PID    __GmRPID;                                                 /*  定义右电机PID     */
 __PID    __GmSPID;                                                 /*  直线PID     */
 __PID    __GmWPID;                                                 /*  旋转PID     */
static uint8_t     __GucMouseState                   = __STOP;             /*  保存电脑鼠当前运行状态      */
static int32_t     __GiMaxSpeed                      = SEARCHSPEED;        /*  保存允许运行的最大速度      */
static int32_t     __GiMinSpeed                      = SEARCHSPEED;
static uint8_t     __GucDistance[5]                  = {0};                /*  记录传感器状态              */
uint16_t    GusFreq_F                         = 36200;   //33.8,33,327        /*  前方红外频率              */
uint16_t    GusFreq_FJ                        = 19200;   //26.3,266,275              /*  前方近距红外频率              */
uint16_t    GusFreq_X                         = 30000;   //35,33.8          /*  斜45度红外频率              */
uint16_t    GusFreq_LF                        = 31700;   //34000           /*  左右红外远距频率              */
uint16_t    GusFreq_L                         = 18300;              /*  左右红外近距频率              */
static  float   GsTpusle_T                       = 0;    //int16_t               /*  左轮校正减少的速度值              */
static uint8_t     GuiSpeedCtr                       = 0;
static int16_t    GuiTpusle_LR                      = 0;
static uint16_t    GuiTpusle_S                       = 0;
static uint8_t     GucFrontNear                      = 0;
static float jiao = 0;
static float Bjiao = 0;
static float Sjiao = 0;
uint8_t       map                             = 0;
uint8_t     GucGoHead                     = 0;
uint8_t     GucGoHead1                     = 0;
uint8_t     GucGoHead2                     = 0;
uint16_t    GucFangXiang                      = 0;
uint8_t     GucDirTemp                        = 0;
uint16_t    DIS[10] = {0};
uint8_t  		Tab=4;//红外调试选项
uint8_t   	Conturns                               =0;    
uint16_t  	count=0;
uint8_t     m                             = 0;
uint8_t     backflag                        =0;
uint8_t  		GoHead45_flag=0;
extern uint8_t  turn45_flag;
extern u16 voltageDetectRef;
 __IO uint16_t ADC_ConvertedValue[5];
float MouseCar_V;
extern float ADC_ConvertedValueLocal[4]; 
float W;
uint16_t  Sunlight[4];
uint16_t  ucIRCheck[4];
extern uint8_t  usepiancha;
static float W_l;                       //变量作用？？？
static float W_r;
 u32 Angle_TLY[8] = {0}; 
u32 Angle_TLY_All = 0;
u32 Angle_TLY_Average = 0;
u16 voltageDetectRef=2050;
float W;
float W_R;

static float piancha_l;
uint16_t  DisFrX =320    ;//64
uint16_t  DisFlX =240 ;//98
uint16_t  DisRX = 200;
uint16_t  DisLX = 200;
//extern uint8_t  usepiancha=0;
float piancha_vl;
float piancha_vr; 

float dis[2];
//红外原始数据，为了判断是否有挡板
uint16_t  GusDistance_L_Near= 2100;//DISTANCE_L_NEAR_DST;    2700
uint16_t  GusDistance_L_Mid=  1287;//DISTANCE_L_MID_DST;     1700
uint16_t  GusDistance_L_Far=  475;//DISTANCE_L_FAR_DST;      660;
uint16_t  GusDistance_R_Near= 1550;//DISTANCE_R_NEAR_DST;    1600
uint16_t  GusDistance_R_Mid=  947;//DISTANCE_R_MID_DST;     1050
uint16_t  GusDistance_R_Far=  345;//DISTANCE_R_FAR_DST;      450;
uint16_t  GusDistance_FL_Near=1520;//DISTANCE_FL_NEAR_DST;   2100
uint16_t  GusDistance_FR_Near=2300; //DISTANCE_FR_NEAR_DST;  2500
uint16_t  GusDistance_FL_Far =280;//DISTANCE_FL_FAR_DST;     330;
uint16_t  GusDistance_FR_Far =430;//DISTANCE_FR_FAR_DST;     470;

//红外数据转换成距离的数组
float disCheck3[201]=IR_DISTANCE_R_ARR;
float disCheck2[201]=IR_DISTANCE_L_ARR;  
//float disCheck0[201]={145.481,142.234,139.129,136.157,133.309,130.578,127.956,125.438,123.017,120.688,118.446,116.285,114.202,112.192,110.252,108.377,106.566,104.814,103.118,101.477,99.8873,98.3466,96.8527,95.4035,93.9971,92.6316,91.3052,90.0163,88.7633,87.5447,86.3591,85.2053,84.0819,82.9877,81.9217,80.8827,79.8698,78.8819,77.9182,76.9778,76.0598,75.1635,74.288,73.4327,72.597,71.78,70.9812,70.2,69.4359,68.6882,67.9564,67.2401,66.5387,65.8519,65.179,64.5198,63.8738,63.2406,62.6199,62.0112,61.4142,60.8287,60.2542,59.6905,59.1372,58.5941,58.0609,57.5373,57.023,56.5179,56.0217,55.5341,55.0549,54.5839,54.121,53.6658,53.2182,52.778,52.3451,51.9192,51.5002,51.0878,50.6821,50.2827,49.8896,49.5026,49.1216,48.7464,48.3768,48.0129,47.6543,47.3011,46.9531,46.6102,46.2723,45.9392,45.6109,45.2872,44.9681,44.6535,44.3433,44.0373,43.7356,43.4379,43.1443,42.8546,42.5688,42.2868,42.0085,41.7338,41.4627,41.1951,40.9309,40.6701,40.4126,40.1584,39.9073,39.6594,39.4145,39.1726,38.9337,38.6977,38.4645,38.2341,38.0065,37.7815,37.5593,37.3396,37.1224,36.9078,36.6957,36.4859,36.2786,36.0736,35.8709,35.6705,35.4723,35.2763,35.0824,34.8907,34.7011,34.5135,34.3279,34.1443,33.9627,33.783,33.6052,33.4292,33.2551,33.0828,32.9122,32.7435,32.5764,32.411,32.2473,32.0853,31.9249,31.766,31.6088,31.4531,31.2989,31.1462,30.995,30.8453,30.697,30.5502,30.4047,30.2606,30.1179,29.9765,29.8364,29.6977,29.5602,29.424,29.289,29.1553,29.0228,28.8915,28.7614,28.6324,28.5046,28.3779,28.2524,28.1279,28.0046,27.8823,27.7611,27.641,27.5218,27.4037,27.2867,27.1706,27.0555,26.9413,26.8281,26.7159,26.6046,26.4943,26.3848,26.2762,26.1686};
//float disCheck1[201]={616.073,591.789,568.968,547.492,527.257,508.165,490.132,473.079,456.935,441.635,427.121,413.338,400.237,387.774,375.907,364.597,353.81,343.513,333.676,324.273,315.277,306.665,298.415,290.506,282.92,275.639,268.647,261.927,255.467,249.251,243.269,237.509,231.958,226.608,221.447,216.468,211.662,207.02,202.536,198.201,194.009,189.955,186.031,182.232,178.553,174.989,171.535,168.186,164.938,161.787,158.729,155.76,152.877,150.077,147.356,144.711,142.139,139.639,137.206,134.839,132.535,130.292,128.108,125.98,123.907,121.887,119.918,117.998,116.126,114.299,112.517,110.778,109.081,107.424,105.806,104.226,102.682,101.174,99.7,98.2593,96.8508,95.4737,94.1269,92.8095,91.5207,90.2597,89.0255,87.8176,86.635,85.4771,84.3433,83.2327,82.1448,81.079,80.0346,79.011,78.0078,77.0243,76.0601,75.1146,74.1873,73.2777,72.3855,71.5101,70.6512,69.8082,68.9809,68.1688,67.3715,66.5886,65.8199,65.065,64.3235,63.5951,62.8795,62.1764,61.4856,60.8066,60.1393,59.4833,58.8385,58.2045,57.5811,56.9681,56.3652,55.7722,55.1889,54.6151,54.0505,53.495,52.9484,52.4104,51.881,51.3598,50.8468,50.3417,49.8445,49.3548,48.8726,48.3978,47.9301,47.4694,47.0157,46.5686,46.1282,45.6942,45.2666,44.8452,44.4298,44.0205,43.617,43.2193,42.8272,42.4406,42.0595,41.6837,41.3131,40.9476,40.5871,40.2316,39.8809,39.535,39.1937,38.857,38.5248,38.1971,37.8736,37.5544,37.2394,36.9285,36.6217,36.3188,36.0198,35.7246,35.4332,35.1455,34.8614,34.5809,34.3039,34.0303,33.7601,33.4933,33.2298,32.9694,32.7123,32.4583,32.2073,31.9594,31.7144,31.4723,31.2331,30.9968,30.7632,30.5324,30.3042,30.0787,29.8559,29.6355,29.4178,29.2025,28.9896};

float speed_r[278]={0.00,0.09,0.18,0.26,0.35,0.44,0.53,0.62,0.71,0.79,0.88,0.97,1.06,1.15,1.24,1.32,1.41,1.50,1.59,1.68,1.76,1.85,1.94,2.03,2.12,2.21,2.29,2.38,2.47,2.56,2.65,2.74,2.82,2.91,3.00,3.09,3.18,3.26,3.35,3.44,3.53,3.62,3.71,3.79,3.88,3.97,4.06,4.15,4.24,4.32,4.41,4.50,4.59,4.68,4.76,4.85,4.94,5.03,5.12,5.21,5.29,5.38,5.47,5.56,5.65,5.74,5.82,5.91,6.00,6.09,6.18,6.26,6.35,6.44,6.53,6.62,6.71,6.79,6.88,6.97,7.06,7.15,7.24,7.32,7.41,7.50,7.59,7.68,7.76,7.85,7.94,8.03,8.12,8.21,8.29,8.38,8.47,8.56,8.65,8.74,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.74,8.65,8.56,8.47,8.38,8.29,8.21,8.12,8.03,7.94,7.85,7.76,7.68,7.59,7.50,7.41,7.32,7.24,7.15,7.06,6.97,6.88,6.79,6.71,6.62,6.53,6.44,6.35,6.26,6.18,6.09,6.00,5.91,5.82,5.74,5.65,5.56,5.47,5.38,5.29,5.21,5.12,5.03,4.94,4.85,4.76,4.68,4.59,4.50,4.41,4.32,4.24,4.15,4.06,3.97,3.88,3.79,3.71,3.62,3.53,3.44,3.35,3.26,3.18,3.09,3.00,2.91,2.82,2.74,2.65,2.56,2.47,2.38,2.29,2.21,2.12,2.03,1.94,1.85,1.76,1.68,1.59,1.50,1.41,1.32,1.24,1.15,1.06,0.97,0.88,0.79,0.71,0.62,0.53,0.44,0.35,0.26,0.18,0.09,0.00};
float speed_l[278]={0.00,0.09,0.18,0.26,0.35,0.44,0.53,0.62,0.71,0.79,0.88,0.97,1.06,1.15,1.24,1.32,1.41,1.50,1.59,1.68,1.76,1.85,1.94,2.03,2.12,2.21,2.29,2.38,2.47,2.56,2.65,2.74,2.82,2.91,3.00,3.09,3.18,3.26,3.35,3.44,3.53,3.62,3.71,3.79,3.88,3.97,4.06,4.15,4.24,4.32,4.41,4.50,4.59,4.68,4.76,4.85,4.94,5.03,5.12,5.21,5.29,5.38,5.47,5.56,5.65,5.74,5.82,5.91,6.00,6.09,6.18,6.26,6.35,6.44,6.53,6.62,6.71,6.79,6.88,6.97,7.06,7.15,7.24,7.32,7.41,7.50,7.59,7.68,7.76,7.85,7.94,8.03,8.12,8.21,8.29,8.38,8.47,8.56,8.65,8.74,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.82,8.74,8.65,8.56,8.47,8.38,8.29,8.21,8.12,8.03,7.94,7.85,7.76,7.68,7.59,7.50,7.41,7.32,7.24,7.15,7.06,6.97,6.88,6.79,6.71,6.62,6.53,6.44,6.35,6.26,6.18,6.09,6.00,5.91,5.82,5.74,5.65,5.56,5.47,5.38,5.29,5.21,5.12,5.03,4.94,4.85,4.76,4.68,4.59,4.50,4.41,4.32,4.24,4.15,4.06,3.97,3.88,3.79,3.71,3.62,3.53,3.44,3.35,3.26,3.18,3.09,3.00,2.91,2.82,2.74,2.65,2.56,2.47,2.38,2.29,2.21,2.12,2.03,1.94,1.85,1.76,1.68,1.59,1.50,1.41,1.32,1.24,1.15,1.06,0.97,0.88,0.79,0.71,0.62,0.53,0.44,0.35,0.26,0.18,0.09,0.00};
float gyro_r[250]={0.00,0.00,0.01,0.02,0.03,0.05,0.08,0.11,0.14,0.18,0.23,0.28,0.34,0.40,0.47,0.54,0.62,0.70,0.79,0.88,0.97,1.08,1.19,1.30,1.42,1.54,1.67,1.80,1.94,2.08,2.23,2.39,2.54,2.71,2.88,3.05,3.23,3.42,3.61,3.80,4.00,4.21,4.42,4.63,4.85,5.08,5.31,5.55,5.79,6.03,6.29,6.54,6.80,7.07,7.34,7.62,7.90,8.19,8.48,8.78,9.08,9.39,9.70,10.02,10.34,10.67,11.01,11.34,11.69,12.04,12.39,12.75,13.11,13.48,13.86,14.24,14.62,15.01,15.41,15.81,16.21,16.62,17.04,17.46,17.89,18.32,18.75,19.19,19.64,20.09,20.55,21.01,21.48,21.95,22.43,22.91,23.40,23.89,24.39,24.89,25.40,25.91,26.42,26.94,27.45,27.96,28.48,28.99,29.50,30.02,30.53,31.04,31.56,32.07,32.58,33.09,33.61,34.12,34.63,35.15,35.66,36.17,36.69,37.20,37.71,38.23,38.74,39.25,39.76,40.28,40.79,41.30,41.82,42.33,42.84,43.36,43.87,44.38,44.90,45.41,45.92,46.44,46.95,47.46,47.97,48.49,49.00,49.51,50.03,50.54,51.05,51.57,52.08,52.59,53.11,53.62,54.13,54.64,55.16,55.67,56.18,56.70,57.21,57.72,58.24,58.75,59.26,59.78,60.29,60.80,61.32,61.83,62.34,62.85,63.37,63.88,64.39,64.91,65.41,65.92,66.42,66.91,67.40,67.88,68.35,68.83,69.29,69.76,70.21,70.66,71.11,71.55,71.99,72.42,72.84,73.27,73.68,74.09,74.50,74.90,75.29,75.68,76.07,76.45,76.82,77.19,77.55,77.91,78.27,78.62,78.96,79.30,79.63,79.96,80.28,80.60,80.92,81.22,81.53,81.82,82.12,82.40,82.69,82.96,83.23,83.50,83.76,84.02,84.27,84.52,84.76,84.99,85.23,85.45,85.67,85.89,86.10,86.4,86.8,87.3,87.8,88.0,88.4,88.7,89.1,89.6,90};
float gyro_l[250]={0.00,0.00,0.01,0.02,0.03,0.05,0.08,0.11,0.14,0.18,0.23,0.28,0.34,0.40,0.47,0.54,0.62,0.70,0.79,0.88,0.97,1.08,1.19,1.30,1.42,1.54,1.67,1.80,1.94,2.08,2.23,2.39,2.54,2.71,2.88,3.05,3.23,3.42,3.61,3.80,4.00,4.21,4.42,4.63,4.85,5.08,5.31,5.55,5.79,6.03,6.29,6.54,6.80,7.07,7.34,7.62,7.90,8.19,8.48,8.78,9.08,9.39,9.70,10.02,10.34,10.67,11.01,11.34,11.69,12.04,12.39,12.75,13.11,13.48,13.86,14.24,14.62,15.01,15.41,15.81,16.21,16.62,17.04,17.46,17.89,18.32,18.75,19.19,19.64,20.09,20.55,21.01,21.48,21.95,22.43,22.91,23.40,23.89,24.39,24.89,25.40,25.91,26.42,26.94,27.45,27.96,28.48,28.99,29.50,30.02,30.53,31.04,31.56,32.07,32.58,33.09,33.61,34.12,34.63,35.15,35.66,36.17,36.69,37.20,37.71,38.23,38.74,39.25,39.76,40.28,40.79,41.30,41.82,42.33,42.84,43.36,43.87,44.38,44.90,45.41,45.92,46.44,46.95,47.46,47.97,48.49,49.00,49.51,50.03,50.54,51.05,51.57,52.08,52.59,53.11,53.62,54.13,54.64,55.16,55.67,56.18,56.70,57.21,57.72,58.24,58.75,59.26,59.78,60.29,60.80,61.32,61.83,62.34,62.85,63.37,63.88,64.39,64.91,65.41,65.92,66.42,66.91,67.40,67.88,68.35,68.83,69.29,69.76,70.21,70.66,71.11,71.55,71.99,72.42,72.84,73.27,73.68,74.09,74.50,74.90,75.29,75.68,76.07,76.45,76.82,77.19,77.55,77.91,78.27,78.62,78.96,79.30,79.63,79.96,80.28,80.60,80.92,81.22,81.53,81.82,82.12,82.40,82.69,82.96,83.23,83.50,83.76,84.02,84.27,84.52,84.76,84.99,85.23,85.45,85.67,85.89,86.10,86.4,86.8,87.3,87.8,88.0,88.4,88.7,89.1,89.6,90};

uint8_t  GoHead45_fx=0;

u8 flag=0;
u8 ir_flag=0;
//u8 mm=0;

u8 backflag2=0;
u16 time;

uint8_t  flag_left                            =0;
uint8_t  flag_right                           =0; 
extern uint8_t  zongdianx;
extern uint8_t  zongdiany;


uint16_t  after=0;

extern unsigned char actionsequence[100];
extern int action;

extern uint8_t  STRAIGHT90L;
extern uint8_t  LV45L;
extern uint8_t  LT45L;
extern uint8_t  LV90L;
extern uint8_t  LV135L;
extern uint8_t  RV45L;
extern uint8_t  RT45L;
extern uint8_t  RV90L;
extern uint8_t  RV135L;
extern uint8_t  RT135L;
extern uint8_t  STRAIGHT45L;
extern uint8_t  L180L;
extern uint8_t  R180L;
extern uint8_t  RT90L;
extern uint8_t  LT90L;
extern uint8_t  LT135L;
 
static int16_t  angle_temp;   //转弯角度校正基准
uint8_t  after_turn=0;

uint8_t  start_firstge=1;
uint8_t  start_A=0,start_B,start_C,start_D=0;
uint8_t  quzabo=0;

uint8_t  start_speedr=0;
uint8_t  start_speedl=0;
uint8_t  start_LT45V=0;
uint8_t  start_RT45V=0;
uint8_t  start_LT135L=0;
uint8_t  start_RT135L=0;
uint8_t  start_LT90V=0;
uint8_t  start_RT90V=0;
uint8_t  start_LT180=0;
uint8_t  start_RT180=0;

/******data数据******/
bool s_is_auto_sensor_detect = FALSE;

/***************************************Micromouse 函数实现*********************************************/

/*********************************************************************************************************
** Function name:       PIDInit
** Descriptions:        PID初始化
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void PIDInit(void) 
{  
    __GmLPID.usEncoder_new = 32768;
    //__GmLPID.usEncoder_last = 65535;
    __GmLPID.usFeedBack = 0 ;  //速度反馈值
    __GmLPID.sFeedBack = 0 ;
    
    __GmRPID.usEncoder_new = 32768;
    //__GmRPID.usEncoder_last = 65535;
    __GmRPID.usFeedBack = 0 ;  //速度反馈值
    __GmRPID.sFeedBack = 0 ;
    
    __GmSPID.sRef = 0 ;         // 速度设定值 
    __GmSPID.sFeedBack = 0 ;        
    __GmSPID.sPreError = 0 ;    // 前一次，速度误差,,vi_Ref - vi_FeedBack 
    __GmSPID.sPreDerror = 0 ;   // 前一次，速度误差之差，d_error-PreDerror; 
        
    __GmSPID.fKp = __KP; 
    __GmSPID.fKi = __KI;
    __GmSPID.fKd = __KD; 
       
    __GmSPID.iPreU = 0 ;      //电机控制输出值 
    
    __GmWPID.sRef = 0 ;        //速度设定值 
    __GmWPID.sFeedBack = 0 ;       
    __GmWPID.sPreError = 0 ;   //前一次，速度误差,,vi_Ref - vi_FeedBack 
    __GmWPID.sPreDerror = 0 ;   //前一次，速度误差之差，d_error-PreDerror; 
    
    __GmWPID.fKp = __KP;  //30
    __GmWPID.fKi = __KI;  //0.1,0.01
    __GmWPID.fKd = __KD; 

    __GmWPID.iPreU = 0 ;      //电机控制输出值 
}

/*********************************************************************************************************
** Function name:       __SPIDContr
** Descriptions:        直线PID控制
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void __SPIDContr(void) 
{ 
    float  error,d_error,dd_error;
    static uint8_t    K_I=1;
    error = __GmSPID.sRef - __GmSPID.sFeedBack; // 偏差计算
    d_error = error - __GmSPID.sPreError; 
    dd_error = d_error - __GmSPID.sPreDerror;
    
    if(error> Deadband)  /*  +-3 之内，不计误差 */
      error -= Deadband;
    else if(error < -Deadband)
      error += Deadband;
    else
      error = 0;
    
     /* 偏差过大，不要积分，避免积分饱和 */
    if((error > error_IMAX)||(error < -error_IMAX))
      K_I=0;
    else
      K_I=1;
    
    __GmSPID.sPreError = error; //存储当前偏差 
    __GmSPID.sPreDerror = d_error;
//    if((__GmSPID.iPreU < U_MAX)&&(__GmSPID.iPreU > -U_MAX))
    __GmSPID.iPreU += (int16_t )(  __GmSPID.fKp * d_error + K_I*__GmSPID.fKi * error  + __GmSPID.fKd*dd_error); 
}
/*********************************************************************************************************
** Function name:       __WPIDContr
** Descriptions:        旋转方向PID控制
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void __WPIDContr(void) 
{ 
    float  error,d_error,dd_error; 
    static uint8_t    K_I=1;
    error = __GmWPID.sRef + 0.5*GsTpusle_T -  __GmWPID.sFeedBack; // 偏差计算
    d_error = error - __GmWPID.sPreError; 
    dd_error = d_error - __GmWPID.sPreDerror;
    if(error> Deadband)
      error -= Deadband;
    else if(error < -Deadband)
      error += Deadband;
    else
      error = 0;
    if((error > error_IMAX)||(error < -error_IMAX))
      K_I=0;
    else
      K_I=1;
    
    __GmWPID.sPreError = error; //存储当前偏差 
    __GmWPID.sPreDerror = d_error;
//		   if((__GmWPID.iPreU < U_MAX)&&(__GmWPID.iPreU > -U_MAX))
    __GmWPID.iPreU += (int16_t )(  __GmWPID.fKp * d_error + K_I*__GmWPID.fKi * error  + __GmWPID.fKd*dd_error);
        
}

/*********************************************************************************************************
** Function name:      __PIDContr
** Descriptions:        PID控制，通过脉冲数控制电机
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void __PIDContr(void)
{
    __SPIDContr();
    __WPIDContr();
    __GmLeft.sSpeed = __GmSPID.iPreU - __GmWPID.iPreU ;//为什么占空比要这么减
    if(__GmLeft.sSpeed>=0){
     __GmLeft.cDir=__MOTORGOAHEAD; 
    if( __GmLeft.sSpeed >= U_MAX )   //速度PID，防止调节最高溢出 
       __GmLeft.sSpeed = U_MAX;      
    if( __GmLeft.sSpeed <= U_MIN ) //速度PID，防止调节最低溢出  
       __GmLeft.sSpeed = U_MIN;
    }
    else{
      __GmLeft.cDir=__MOTORGOBACK;
      __GmLeft.sSpeed *=-1; 
    if( __GmLeft.sSpeed >= U_MAX )   //速度PID，防止调节最高溢出 
       __GmLeft.sSpeed = U_MAX;      
    if( __GmLeft.sSpeed <= U_MIN ) //速度PID，防止调节最低溢出  
       __GmLeft.sSpeed = U_MIN;
    }
      
    __GmRight.sSpeed = __GmSPID.iPreU + __GmWPID.iPreU ;
    if(__GmRight.sSpeed>=0){
     __GmRight.cDir=__MOTORGOAHEAD; 
    if( __GmRight.sSpeed >= U_MAX )   //速度PID，防止调节最高溢出 
       __GmRight.sSpeed = U_MAX;      
    if( __GmRight.sSpeed <= U_MIN ) //速度PID，防止调节最低溢出  
       __GmRight.sSpeed = U_MIN;
    }
    else{
      __GmRight.cDir=__MOTORGOBACK;
      __GmRight.sSpeed *=-1; 
    if( __GmRight.sSpeed >= U_MAX )   //速度PID，防止调节最高溢出 
       __GmRight.sSpeed = U_MAX;      
    if( __GmRight.sSpeed <= U_MIN ) //速度PID，防止调节最低溢出  
       __GmRight.sSpeed = U_MIN;
    }
    __rightMotorContr();
    __leftMotorContr();
    
}

float _jueduizhi(float x)
{
    if(x<0)x=-x;
    return x;
}

/*********************************************************************************************************
** Function name:       __Encoder
** Descriptions:        采集编码器输出的脉冲
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
float zhixianjuli=0;
float bianmaqijiaodu=0;
uint8_t  zanshi=0;
static u16 codernumber=0;
void __Encoder(void)
{   
    static u16 Dir_L;
    static u16 Dir_R;
    __GmLPID.usEncoder_new = TIM_GetCounter(TIM2)*5;
    __GmRPID.usEncoder_new = TIM_GetCounter(TIM3)*5;
    Dir_R=TIM3->CR1;
    Dir_R=(Dir_R&0x0010)>>4;	
	
    Dir_L=TIM2->CR1;
    Dir_L=(Dir_L&0x0010)>>4;	
    if(Dir_L==1)//向下计数  向后退     计算速度  剩余移动距离 方向 
    {
        __GmLPID.usFeedBack = 32768 - __GmLPID.usEncoder_new; //计时器计数65535个脉冲
        TIM_SetCounter(TIM2, 32768);
        __GmLeft.uiPulseCtr += __GmLPID.usFeedBack;	 //电机已运行的脉冲
        __GmLeft.cRealDir = __MOTORGOBACK;
        __GmLPID.sFeedBack= -1*__GmLPID.usFeedBack;		//速度反馈值
    }
    else
    {   
        __GmLPID.usFeedBack = __GmLPID.usEncoder_new - 32768;
        TIM_SetCounter(TIM2, 32768);
        codernumber+=__GmLPID.usFeedBack;
        __GmLeft.uiPulseCtr += __GmLPID.usFeedBack;
        __GmLeft.cRealDir = __MOTORGOAHEAD;
        __GmLPID.sFeedBack= __GmLPID.usFeedBack; 
    }

    if(Dir_R==1)//向下计数  前进
    {
        __GmRPID.usFeedBack = 32768 - __GmRPID.usEncoder_new;
        TIM_SetCounter(TIM3, 32768);
        __GmRight.uiPulseCtr += __GmRPID.usFeedBack;
        __GmRight.cRealDir = __MOTORGOAHEAD;
        __GmRPID.sFeedBack = __GmRPID.usFeedBack;
    }  
    else
    { 
        __GmRPID.usFeedBack = __GmRPID.usEncoder_new - 32768;
        TIM_SetCounter(TIM3, 32768);
        __GmRight.uiPulseCtr += __GmRPID.usFeedBack;   
        __GmRight.cRealDir = __MOTORGOBACK;
        __GmRPID.sFeedBack = -1*__GmRPID.usFeedBack;  
    }
    __GmSPID.sFeedBack = (__GmRPID.sFeedBack + __GmLPID.sFeedBack)/2 ;
    __GmWPID.sFeedBack = (__GmRPID.sFeedBack - __GmLPID.sFeedBack)/2 ;
}






void run(void)
{
    __GmRight.cDir = __MOTORGOAHEAD;
    __GmRight.sSpeed = 1000;
    __GmLeft.cDir = __MOTORGOAHEAD;
    __GmLeft.sSpeed = 1000;
    __rightMotorContr();
    __leftMotorContr();
}

/*********************************************************************************************************
** Function name:       __rightMotorContr
** Descriptions:        右直流电机驱动
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void __rightMotorContr(void)
{
    switch (__GmRight.cDir) 
    {
        case __MOTORGOAHEAD:
        {
            TIM_SetCompare3(TIM1,0);            
            TIM_SetCompare4(TIM1,__GmRight.sSpeed);
            break;
        }

        case __MOTORGOBACK: 
        {
            TIM_SetCompare3(TIM1,__GmRight.sSpeed);            
            TIM_SetCompare4(TIM1,0);
            break;
        }
    		
        case __MOTORGOSTOP:
        {
            TIM_SetCompare3(TIM1,0);
            TIM_SetCompare4(TIM1,0);
            break;
        }

        default:
            break; 
    }
}

/*********************************************************************************************************
** Function name:       __leftMotorContr
** Descriptions:        左直流电机驱动
** input parameters:    __GmLeft.cDir :电机运行方向
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void __leftMotorContr(void)
{
    switch (__GmLeft.cDir) 
    {
        case __MOTORGOAHEAD:
        {
            TIM_SetCompare1(TIM1,0);                                          
            TIM_SetCompare2(TIM1,__GmLeft.sSpeed);
            break;
        }

        case __MOTORGOBACK:
        {
            TIM_SetCompare1(TIM1,__GmLeft.sSpeed);                                          
            TIM_SetCompare2(TIM1,0);
            break;
        }
    		
        case __MOTORGOSTOP:
        {
            TIM_SetCompare1(TIM1,0);                                          
            TIM_SetCompare2(TIM1,0);
            break;
        }
    		
        default:
            break;
    }
}

/*********************************************************************************************************
** Function name:       __SpeedUp
** Descriptions:        电脑鼠加速程序
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void __SpeedUp (void)
{
    uint16_t  Speed;
    Speed=__GmSPID.sFeedBack;   // __GmSPID.sFeedBack = (__GmRPID.sFeedBack + __GmLPID.sFeedBack)/2 
    if(__GmSPID.sRef<__GiMaxSpeed)    //GiMaxSpeed = SEARCHSPEED
    {
        if(Speed >=__GmSPID.sRef)
        {
            __GmSPID.sRef=__GmSPID.sRef+8;//8
        }
    }   
}
/*********************************************************************************************************
** Function name:       __SpeedDown
** Descriptions:        电脑鼠减速程序
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void __SpeedDown (void)
{
    uint16_t  Speed;
    Speed=__GmSPID.sFeedBack;
    if(__GmSPID.sRef>=MINSPEED)
    {
      if(Speed <=__GmSPID.sRef+3)
      {
       __GmSPID.sRef=__GmSPID.sRef-10;
      }
    }
}


/*********************************************************************************************************
** Function name:       startCheck
** Descriptions:        读取按键
** input parameters:    无
** output parameters:   无
** Returned value:      true:  按键已按下
**                      false: 按键未按下
*********************************************************************************************************/
uint8_t  startCheck (void)
{
    if (GPIO_ReadInputDataBit(GPIOB, __START) == 0) 
    {
        delay_ms(5);
        while(GPIO_ReadInputDataBit(GPIOB, __START) == 0);
        return(true);
    }
    else 
    {
        return(false);
    }
}





u32 GyroscopeDebug[8] = {0};
/*
SourceDate : 采样值存储地址
NewDate : 新采样值
Average ：返回值
*/
void GyroscopeFilter(u32 NewDate,u32 *SourceDate,u32 *Average)
{
    unsigned char i = 0;
    u32 NumMax,NumMin = 0;
    unsigned char MaxCount,MinCount = 0;
    u32 Sum = 0;
    for(i = 0;i < 7;i++)
    {
        *(SourceDate + i) = *(SourceDate + i + 1);   
    }
    *(SourceDate + 7) = NewDate;
    NumMax = *SourceDate;
    NumMin = *SourceDate;
    MaxCount = 0;
    MinCount = 0;
    for(i = 1;i < 8;i++)
    {
        if(*(SourceDate + i) > NumMax)        //如果大于当前最大值 
        {
          NumMax = *(SourceDate + i);
          MaxCount = i;
        }
        else if(*(SourceDate + i) < NumMin )
        {
          NumMin = *(SourceDate + i);
          MinCount = i;
        }
        else
        {}
    }
    if(NumMax == NumMin)
    {
        *Average = NumMax;
    }
    else 
    {
        Sum = 0;
        for(i = 0;i < 8;i++)
        {
          if((i != MaxCount)&&(i != MinCount))
          {
            Sum += *(SourceDate + i);
          }
        }
        *Average = Sum/6;
    }
  
}

float ADCMVdianyar=0;
float ADCMVdianya=0;
float  ADCMVdianyafl=0;
float  ADCMVdianyafr=0;
static float leftdis=0;
static float rightdis=0;


void TIM6_DAC_IRQHandler(void)
{
   
    static uint8_t  ucState = 0;
    static uint16_t integer = 0;      //红外距离表整数部分
    static float    decimal = 0;      //红外距离表小数部分
    static uint16_t integerr= 0;
    static float    decimalr= 0; 
/* 1~4分别代表左前红外、右前红外、左红外 右红外。 */
    TIM_ClearFlag(TIM6,TIM_FLAG_Update);
		filter();
		ADC_ConvertedValue[0] = meter.IR_adc[0];
		ADC_ConvertedValue[1] = meter.IR_adc[1];
		ADC_ConvertedValue[2] = meter.IR_adc[2];
		ADC_ConvertedValue[3] = meter.IR_adc[3];
		ADC_ConvertedValue[4] = meter.Rout_adc;
		MouseCar_V = (float)(meter.Bat_v*3.3/3*15.5/4096);   
	
//	  if(MouseCar_V<7.9)
//			{
//			   GPIO_ResetBits(GPIOD,GPIO_Pin_11);
//			}

    GyroscopeFilter(ADC_ConvertedValue[4],Angle_TLY,&Angle_TLY_Average);

    switch(ucState)
    {
        case 0:
        {
            Sunlight[3] = ADC_ConvertedValue[3];
            __irSendFreq (4);
            break;
        }
            
        case 1:
        {
            ucIRCheck[3] = (ADC_ConvertedValue[3]-Sunlight[3]);

            if(ucIRCheck[3]>35000)
                ucIRCheck[3] = 0;
            
            ADCMVdianyar=ADCmv(ucIRCheck[3]);
            if(ADCMVdianyar < IR_VOLTAGE_MIN) 
                ADCMVdianyar = IR_VOLTAGE_MIN;
            integer=(int)((ADCMVdianyar - IR_VOLTAGE_MIN) / IR_STEP_SIZE);
            decimal=(float)(((int)ADCMVdianyar- IR_VOLTAGE_MIN) % IR_STEP_SIZE)/IR_STEP_SIZE;
            rightdis=(disCheck3[integer]-disCheck3[integer + 1])*decimal+disCheck3[integer + 1];
						dis[1]=rightdis;
               
            __irCLose(4);
            if(ucIRCheck[3]>GusDistance_R_Far)//如果3号红外大于右远距
            {
                __GucDistance[__RIGHT]  |= 0x01;
            }         
            else
            {
                __GucDistance[__RIGHT]  &= 0xfe;              
            } 

            if(ucIRCheck[3]>GusDistance_R_Mid)
            {
                __GucDistance[__RIGHT]  |= 0x02;
            }
            else
            {
                __GucDistance[__RIGHT]  &= 0xfd;
            }  

            if(ucIRCheck[3]>GusDistance_R_Near)
            {
                __GucDistance[__RIGHT]  |= 0x04;
            }
            else
            {
                __GucDistance[__RIGHT]  &= 0xfb;
            }
            break;
        }

        case 2:
        {
            Sunlight[0] = ADC_ConvertedValue[0];
            __irSendFreq (1);
            break;
        }
            
        case 3:
        {
             ucIRCheck[0] = ADC_ConvertedValue[0]-Sunlight[0];

             ADCMVdianyafl=ADCmv(ucIRCheck[0]);
             if(ucIRCheck[0]>30000)
             {
                ucIRCheck[0]=0;
			 }

          /*  if(ADCMVdianyafl<700){ADCMVdianyafl = 700;}
            integerfl=(int)((ADCMVdianyafl-700)/16);//700  16
            decimalfl=(float)(((int)ADCMVdianyafl-700)%16)/16;
            fldis=(disCheck0[integerfl]-disCheck0[integerfl + 1])*decimalfl+disCheck0[integerfl + 1];*/

             __irCLose(1);
          
            if(ucIRCheck[0]>GusDistance_FL_Far)
            {
                __GucDistance[__FRONTL]  |= 0x01;
            }
            else
            {
                __GucDistance[__FRONTL] &= 0xfe;
            }  
            if(ucIRCheck[0]>GusDistance_FL_Near)
            {
                __GucDistance[__FRONTL]  |= 0x02; 
            } 
            else
            {
                __GucDistance[__FRONTL]  &= 0xfd;
            }
            break;
        }

        case 4:
        {
            Sunlight[1] = ADC_ConvertedValue[1];
            __irSendFreq (2);
            break;
        }
            
        case 5:
        {
            ucIRCheck[1] = ADC_ConvertedValue[1]-Sunlight[1];
            ADCMVdianyafr=ADCmv(ucIRCheck[1]);
            if(ucIRCheck[1]>30000)
            {
                ucIRCheck[1]=0; 
            }

         /*  if(ADCMVdianyafr<700){ADCMVdianyafr = 700;}
            integerfr=(int)((ADCMVdianyafr-700)/16);
            decimalfr=(float)(((int)ADCMVdianyafr-700)%16)/16;
            frdis=(disCheck1[integerfr]-disCheck1[integerfr + 1])*decimalfr+disCheck1[integerfr + 1];*/

             __irCLose(2);
            if(ucIRCheck[1]>GusDistance_FR_Far)
            {
                __GucDistance[__FRONTR]  |= 0x01;
            }
            else
            {
                __GucDistance[__FRONTR] &= 0xfe;
            } 
          
            if(ucIRCheck[1]>GusDistance_FR_Near)
            {
                __GucDistance[__FRONTR]  |= 0x02;
            }
            else
            {
                __GucDistance[__FRONTR]  &= 0xfd;
            }          
            if((ucIRCheck[0]>GusDistance_FL_Far)&&(ucIRCheck[1]<GusDistance_FR_Far))
            {
                GucGoHead =1;
            }
            else if((ucIRCheck[0]<GusDistance_FL_Far)&&(ucIRCheck[1]>GusDistance_FR_Far))
            {
                GucGoHead1 =1;
            }
            else if((ucIRCheck[0]>GusDistance_FL_Far)&&(ucIRCheck[1]>GusDistance_FR_Far))
            {
                GucGoHead2 =1;
            }
            else
            {
                GucGoHead =0;
                GucGoHead1 =0;
                GucGoHead2 =0;
            }
            break;
        }
            
        case 6:
        {
            Sunlight[2] = ADC_ConvertedValue[2];
            __irSendFreq (3);
            break;
        }
            
        case 7:
        {
            ucIRCheck[2] = ADC_ConvertedValue[2]-Sunlight[2];
            if(ucIRCheck[2]>30000)
            {
                ucIRCheck[2]=0;
            }
 
            ADCMVdianya=ADCmv(ucIRCheck[2]);
            if(ADCMVdianya < IR_VOLTAGE_MIN) {ADCMVdianya = IR_VOLTAGE_MIN;}
            integerr=(int)((ADCMVdianya-IR_VOLTAGE_MIN) / IR_STEP_SIZE);
            decimalr=(float)(((int)ADCMVdianya-IR_VOLTAGE_MIN) % IR_STEP_SIZE)/IR_STEP_SIZE;
            leftdis=(disCheck2[integerr]-disCheck2[integerr + 1])*decimalr+disCheck2[integerr + 1];//线性取值
            dis[0]=leftdis;
						
             __irCLose(3);
            if(ucIRCheck[2]>GusDistance_L_Far)
            {
                __GucDistance[__LEFT]   |= 0x01;
            }
            else
            {
                __GucDistance[__LEFT]   &= 0xfe;
            }
          
            if(ucIRCheck[2]>GusDistance_L_Mid)
            {
                __GucDistance[__LEFT]   |= 0x02;
            }
            else
            {
                __GucDistance[__LEFT]   &= 0xfd;
            }
          
            if(ucIRCheck[2]>GusDistance_L_Near)
            {
                __GucDistance[__LEFT]   |= 0x04;
            }
            else
            {
                __GucDistance[__LEFT]   &= 0xfb;
            }
            if((__GucDistance[__FRONTR] & 0x02)&&(__GucDistance[__FRONTL] & 0x02))
            {
              GucFrontJinju = 1;
            }
            else 
            {
              GucFrontJinju = 0;
            }
            //GyroscopeFilter(Angle_TLY,0);
            break;
		}

        default:
            break;
    }
    ucState++;
    ucState = ucState % 8;
}


// 设置是否开机自动标定传感器数据
void setAutoSensorCalibrate(bool is_auto)
{
    s_is_auto_sensor_detect = is_auto;
}

bool getAutoSensorCalibrate(void)
{
    return s_is_auto_sensor_detect;
}

//搜索和普通矫正
void NormalStraightCorrect(void)
{
    if(leftdis<g_sensor_params.ir_go_straight_limit_l)
    {
        GsTpusle_T = 0.5 * (leftdis - IR_GO_STRAIGHT_L);
        __PIDContr();
    }
    else if(rightdis<g_sensor_params.ir_go_straight_limit_r)
    {
        GsTpusle_T =-0.5 *(rightdis - IR_GO_STRAIGHT_R);
        __PIDContr();
    }
    else
    {
        GsTpusle_T = 0;
        __PIDContr();
    }
}

//陀螺仪矫正
void GyroCorrect(void)
{
    voltageDetect();
    GsTpusle_T = 3*jiao;
    __PIDContr();
}

//45度冲刺斜线矫正
void Diagonal45Correct(void)
{
    if((ucIRCheck[0]>DisFlX))//&&(!zuihouyige))//左前
    {
        GsTpusle_T=-20;
        voltageDetect(); 
        __PIDContr();      
    }
    else if((ucIRCheck[1]>DisFrX))//&&(!zuihouyige))//右前
    {
        GsTpusle_T=20;
        voltageDetect();
        __PIDContr();
    }
    else if((ucIRCheck[0]<DisFrX)&&(ucIRCheck[1]<DisFlX))//左前，右前都无墙
    {
        if(leftdis<43)//37
        {
            GsTpusle_T=10.0*(leftdis - 43);//
            voltageDetect(); 
            __PIDContr();
        }
        else if(rightdis<45)
        {
            GsTpusle_T=-10.0*(rightdis - 45);//75
            voltageDetect(); 
            __PIDContr();
        }
        else
        {
            voltageDetect();
            GsTpusle_T = 3*jiao;
            __PIDContr();
        }
    }
    else
    {
        GsTpusle_T=0;
    }
    __PIDContr();
}

//45度冲刺90VR矫正
void Diagonal90VRCorrect(void)
{
    if(ucIRCheck[1]>DisFrX)
    {
        GsTpusle_T=20;
        voltageDetect();
        __PIDContr();
    }  
    else 
    {
        if(rightdis<42)
        {
            GsTpusle_T=-10.0*(rightdis - 42);
            voltageDetect(); 
            __PIDContr();
        }
        else
        {
            voltageDetect();
            GsTpusle_T = 3*jiao;
            __PIDContr();
        }
    }
    __PIDContr();
}

//45度冲刺90VL矫正
void Diagonal90VLCorrect(void)
{
     if(ucIRCheck[0]>DisFlX)
     {
         GsTpusle_T=-20;
         voltageDetect();
         __PIDContr();
     }  
     else 
     {
         if(leftdis<37)
         {
             GsTpusle_T=10.0*(leftdis - 37);
             voltageDetect(); 
             __PIDContr();
         }
         else
         {
             voltageDetect();
             GsTpusle_T = 3*jiao;
             __PIDContr();
         }
     }
     __PIDContr();
}

//45度冲刺直线矫正
void DiagonalStraightCorrect(void)
{
    if(leftdis<37)
    {
        GsTpusle_T = 0.8*(leftdis - 37);  //37
        __PIDContr();
    }
    else if(rightdis<42)
    {
        GsTpusle_T =- 0.8*(rightdis - 42); //54
        __PIDContr();
    }
    else
    {
        GsTpusle_T=0;  
        __PIDContr();
    }
}

/*********************************************************************************************************
** Function name:       SysTick_Handler
** Descriptions:        定时中断扫描。
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
uint8_t  zuihouyige=0;

uint16_t  lingshiL,lingshiR,lingshizuixiaoL,lingshizuixiaoR=0;
uint8_t  lingshichengliL,lingshichengliR=0;

bool s_is_mouse_stability = FALSE; //初始为不稳定状态
bool s_mouse_stability_start = TRUE;  //开始采集100个数
uint16_t  s_auto_calibrate_timer = 0; //定时器累加
uint32_t  s_auto_gyro_sum = 0;  //陀螺仪原始值求和
uint32_t  s_auto_zero_gyro_temp = 0; //输出的陀螺仪零点值比较
uint32_t  s_auto_zero_gyro = 0; //输出的陀螺仪零点值

uint16_t time = 0;
uint16_t A;

void mouse_drive_realtime_tick(void)
{  
    static int8_t  k=0;
    //是否自校正，需要做测试
    if(TRUE == getAutoSensorCalibrate())
    {
        if(FALSE == s_is_mouse_stability) //不稳定状态
        {
            s_auto_calibrate_timer++;
            if(TRUE == s_mouse_stability_start) //开始采集100个数
            {
                //采集100个点作为起始陀螺仪零点
                s_auto_gyro_sum += Angle_TLY_Average;
 
                if(s_auto_calibrate_timer == 100)
                {
                    //获取100个点的平均值
                    s_auto_zero_gyro_temp = s_auto_gyro_sum/100;
                    s_mouse_stability_start = FALSE; //采集完毕
                }
            }

            //如果接下来的10个数都在100个点的平均值的上下10范围内，则说明鼠现在是稳定的
            if((100 < s_auto_calibrate_timer)&&(s_auto_calibrate_timer < 111))
            {
                int32_t  gyro_temp = 0;
                gyro_temp = s_auto_zero_gyro_temp - Angle_TLY_Average;

                //10是经验值，需要做测试
                if((10 < gyro_temp)||(-10 > gyro_temp))
                {
                    if(110 == s_auto_calibrate_timer)
                    {
                        s_is_mouse_stability = TRUE;
                        s_auto_gyro_sum = 0;
                        s_auto_zero_gyro_temp = 0;
                        s_auto_gyro_sum = 0;
                        s_auto_calibrate_timer = 0;
                    }
                }
                else
                {
                    //不稳定情况
                    s_auto_gyro_sum = 0;
                    s_auto_zero_gyro_temp = 0;
                    s_auto_gyro_sum = 0;
                    s_auto_calibrate_timer = 0;
                    s_mouse_stability_start = TRUE; //重新采集
                    s_is_mouse_stability = FALSE; //不稳定，重新采集
                }
            }

        }
        else
        {
            //稳定态，采集3000个点做平均值
            s_auto_gyro_sum += Angle_TLY_Average;
            s_auto_calibrate_timer++;
            if(s_auto_calibrate_timer == 3000)
            {
                s_auto_zero_gyro = s_auto_gyro_sum/3000;
                jiao=0;
            }
        }
    }


    __Encoder();           // 编码器
    TIM6_DAC_IRQHandler(); // 红外测距的

    switch (__GmRight.cState) 
    {
        case __MOTORSTOP:                                                   /*  停止，同时清零速度和脉冲值  */
        {
            __GmRight.uiPulse    = 0;
            __GmRight.uiPulseCtr = 0;
            __GmLeft.uiPulse    = 0;
            __GmLeft.uiPulseCtr = 0;
            break;
        }

        case __WAITONESTEP:      /*暂停一步    */
        {
          break;
        }

        case __MOTORRUN:      /*电机运行    */
        {
            if (__GucMouseState == __GOAHEAD) //搜索和普通话冲刺的直线矫正START  __GucMouseState电脑鼠的当前运行状态
            {
                NormalStraightCorrect(); //搜索矫正

                if(GuiSpeedCtr==__SPEEDUP)
                { 
                    k=(k+1)%5;      // 0-4  loop
                    if(k==4)
                      __SpeedUp();
                }
                else if(GuiSpeedCtr==__SPEEDDOWN)
                {
                    k=(k+1)%10;
                    if(k==5)
                      __SpeedDown();
                }
                else;
            }//搜索和普通话冲刺的直线矫正END
            else if(__GucMouseState == __AFTER)//陀螺仪矫正
            {
                GyroCorrect();
            }
            else if (__GucMouseState == __GOAHEAD_45)  //斜线45矫正
            {
                Diagonal45Correct(); //斜线矫正

                if(GuiSpeedCtr==__SPEEDUP)
                { 
                    k=(k+1)%10;//20
                    if(k==9)
                    __SpeedUp();
                }
                else if(GuiSpeedCtr==__SPEEDDOWN)
                {
                    k=(k+1)%10;
                    if(k==5)
                    __SpeedDown();
                }
                else;
            }
            else if(__GucMouseState == __RUN90VR) //连续90V型转弯右转
            {
                Diagonal90VRCorrect();
            }
            else if(__GucMouseState == __RUN90VL)  //连续90V型转弯左转
            {
                Diagonal90VLCorrect();
            }
            else if (__GucMouseState == __SPURT45) //斜线45冲刺，直线矫正（非斜线/）
            {                              
                DiagonalStraightCorrect();

                if(GuiSpeedCtr==__SPEEDUP)
                { 
                    k=(k+1)%5;//20
                    if(k==4)
                    __SpeedUp();
                }
                else if(GuiSpeedCtr==__SPEEDDOWN)
                {
                    k=(k+1)%10;
                    if(k==5)
                    __SpeedDown(); 
                }
                else;
            }//斜线45冲刺，直线矫正（非斜线/）END
            else //转弯时的陀螺仪积分
            {
                GsTpusle_T = 0;
                voltageDetect1();
//                voltageDetect();
            }
            __PIDContr();     
            break;
        }
        default:
            break;
    }           
}

void SysTick_Handler(void)
{
    mouse_runtime_isr_tick();
}

//mansu
//冲刺、返回时的直线行驶函数
void mouseGoahead_liang (int8_t   cNBlock)                                    //连续转弯用
{
   
   int8_t  cL = 0, cR = 0, cCoor = 1;
__GucMouseState   = __GOAHEAD;
   __GmLeft.uiPulse =0;          
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =0;           
   __GmRight.uiPulseCtr=0;
    GuiSpeedCtr=__SPEEDUP;
    if (__GmLeft.cState) {
        cCoor = 0;
    }
    GucFangXiang = GucDirTemp;
    if(((GmcMouse.cX==7)&&(GmcMouse.cY==7))|| 
       ((GmcMouse.cX==8)&&(GmcMouse.cY==8))||
       ((GmcMouse.cX==7)&&(GmcMouse.cY==8))||
       ((GmcMouse.cX==8)&&(GmcMouse.cY==7)))
    {
       cL = 0;
       cR = 0;
       GuiTpusle_LR = 0;
       GuiTpusle_S  = 0;
    }
    if((__GucMouseState==__TURNRIGHT)||(__GucMouseState==__TURNLEFT))
    {
        __GmLeft.uiPulseCtr = 30000;       //1182(34mm)
        __GmRight.uiPulseCtr = 30000;
    }
    
    __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
    __GucMouseState   = __GOAHEAD;
   // __GiMaxSpeed      =   25;
    __GmRight.uiPulse = __GmRight.uiPulse + cNBlock * g_motion_params.one_block ;
    __GmLeft.uiPulse  = __GmLeft.uiPulse  + cNBlock * g_motion_params.one_block ;
    __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
    
    if(cNBlock > 5)
    {
        __GiMaxSpeed=340;
    }
    else if(cNBlock == 5)
    {
        __GiMaxSpeed=320;
    }
    else if(cNBlock == 4)
    {
        __GiMaxSpeed=300;
    }
    else if(cNBlock == 3)
    {
        __GiMaxSpeed=280;
    }
    else if(cNBlock == 2)
    {
      __GiMaxSpeed=280;
    }
    else  __GiMaxSpeed=180;
    
    
    while (__GmLeft.cState != __MOTORSTOP)
    {
        if (__GmLeft.uiPulseCtr >= g_motion_params.one_block)     /*  判断是否走完一格            */
        {
            __GmLeft.uiPulse    -= g_motion_params.one_block;
            __GmLeft.uiPulseCtr -= g_motion_params.one_block;
            if (cCoor) {
                cNBlock--;
                if(cNBlock==0)
                   goto End;
             /*   if(cNBlock<cB-1)//给回速一个时间
                  GuiSpeedCtr=__SPEEDUP;*/
            } else {
                cCoor = 1;
            }
        }

        if (__GmRight.uiPulseCtr >= g_motion_params.one_block) { /*  判断是否走完一格            */
            __GmRight.uiPulse    -= g_motion_params.one_block;
            __GmRight.uiPulseCtr -= g_motion_params.one_block;
        }
              if(cNBlock < 3)
        {
            if(__GmSPID.sFeedBack>220)
            {              
                __GiMinSpeed=200;
                GuiSpeedCtr= __SPEEDDOWN;
            }          
        }
        
        
        if (cNBlock < 2)   //2//45度时，最后一格走完这么多脉冲后开始检测柱子
        {
           if(__GmSPID.sFeedBack>200)
            {
               __GmSPID.sRef=200;
                GuiSpeedCtr= __SPEEDDOWN;
            }

            while(1)
            {
                if (cL) 
                {                                                       /*  是否允许检测左边            */
                    if  ((__GucDistance[__LEFT]  & 0x01)==0)
                    {                 /*  左边有支路，跳出程序        */
                        goto End;//直接进入下一个动作
                    }
                } 
                else 
                {                                                        /*  左边有墙时开始允许检测左边  */
                    if (ucIRCheck[2]>GusDistance_L_Far) 
                    {
                        cL = 1; 
                    }
                } 
                if (cR) 
                {                                                       /*  是否允许检测右边            */
                    if ((__GucDistance[__RIGHT]  & 0x01)==0)
                    {               /*  右边有支路，跳出程序        */
                        goto End;
                    }
                }
                else 
                {
                    if (ucIRCheck[3]>GusDistance_R_Far)
                    {                       
                        cR = 1;
                    }
                }
            }
        }

   }
    /*
     *  设定运行任务，让电脑鼠走到支路的中心位置
     */
End:     ;
}



void mouseGoahead_liang_f (int8_t   cNBlock)                                    //连续转弯用
{

   int8_t  cL = 0, cR = 0, cCoor = 1,cB;
   __GucMouseState   = __GOAHEAD;
   __GmLeft.uiPulse =0;          
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =0;           
   __GmRight.uiPulseCtr=0;
    GuiSpeedCtr=__SPEEDUP;
    if (__GmLeft.cState) {
        cCoor = 0;
    }
    GucFangXiang = GucDirTemp;
    if(((GmcMouse.cX==7)&&(GmcMouse.cY==7))|| 
         ((GmcMouse.cX==8)&&(GmcMouse.cY==8))||
         ((GmcMouse.cX==7)&&(GmcMouse.cY==8))||
           ((GmcMouse.cX==8)&&(GmcMouse.cY==7))){
       cL = 0;
       cR = 0;
       GuiTpusle_LR = 0;
       GuiTpusle_S  = 0;
    }
    if((__GucMouseState==__TURNRIGHT)||(__GucMouseState==__TURNLEFT))
    {
        __GmLeft.uiPulseCtr = 30000;       //1182(34mm)
        __GmRight.uiPulseCtr = 30000;

    }
    
    cB=cNBlock;
    __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
    __GucMouseState   = __GOAHEAD;
   // __GiMaxSpeed      =   25;
    __GmRight.uiPulse = __GmRight.uiPulse + cNBlock * g_motion_params.one_block ;
    __GmLeft.uiPulse  = __GmLeft.uiPulse  + cNBlock * g_motion_params.one_block ;
    __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
    
    if(cNBlock > 5)
    {
      __GiMaxSpeed=400;//400.360..
    }
    else if(cNBlock == 5)
    {
      __GiMaxSpeed=400;//320.340..
    }
    else if(cNBlock == 4)
    {
      __GiMaxSpeed=400;//320
    }
    else if(cNBlock == 3)
    {
      __GiMaxSpeed=400;//320.300..
    }
    else if(cNBlock == 2)
    {
      __GiMaxSpeed=400;//280.
    }
    else  __GiMaxSpeed=300;//180
    
    while (__GmLeft.cState != __MOTORSTOP)
    {
       
        if (__GmLeft.uiPulseCtr >= g_motion_params.one_block) 
        {                          /*  判断是否走完一格            */
            __GmLeft.uiPulse    -= g_motion_params.one_block;
            __GmLeft.uiPulseCtr -= g_motion_params.one_block;
            if (cCoor) {
                cNBlock--;
                if(cNBlock==0)
                   goto End;
             /*   if(cNBlock<cB-1)//给回速一个时间
                  GuiSpeedCtr=__SPEEDUP;*/
            } else {
                cCoor = 1;
            }
        }
        
        if (__GmRight.uiPulseCtr >= g_motion_params.one_block) {                         /*  判断是否走完一格            */
            __GmRight.uiPulse    -= g_motion_params.one_block;
            __GmRight.uiPulseCtr -= g_motion_params.one_block;
        }
              if(cNBlock < 3)
        {
            if(__GmSPID.sFeedBack>300)//300
            {              
                __GiMinSpeed=300;
                GuiSpeedCtr= __SPEEDDOWN;
            }          
        }
        
        
        if (cNBlock < 2)   //2//45度时，最后一格走完这么多脉冲后开始检测柱子
        {
           if(__GmSPID.sFeedBack>300)
            {
               __GmSPID.sRef=300;
                GuiSpeedCtr= __SPEEDDOWN;
            }
          while(1)
          {
           if (cL) 
           {                                                       /*  是否允许检测左边            */
              if  ((__GucDistance[__LEFT]  & 0x01)==0)
              {                 /*  左边有支路，跳出程序        */
                goto End;//直接进入下一个动作
              }
           } 
           else 
           {                                                        /*  左边有墙时开始允许检测左边  */
              if (ucIRCheck[2]>GusDistance_L_Far) 
              {
                  cL = 1; 
              }
           } 
          if (cR) 
          {                                                       /*  是否允许检测右边            */
              if ((__GucDistance[__RIGHT]  & 0x01)==0)
              {               /*  右边有支路，跳出程序        */
                goto End;
              }
          }
          else 
          {
              if (ucIRCheck[3]>GusDistance_R_Far)
              {                       
                  cR = 1;
              }
          }
         }
        }

   }
    /*
     *  设定运行任务，让电脑鼠走到支路的中心位置
     */
End:     ;
         //GuiSpeedCtr= 3;
         //__GmSPID.sRef=23;
}




void mouseGoahead (int8_t   cNBlock)
{


}


//mansu

void mouseGoahead_L (int8_t   cNBlock)                                    //连续转弯用
{
    int8_t  cL = 0, cR = 0, cCoor = 1,cB;
    int16_t  GuiTpusle_LR_l,GuiTpusle_LR_r;
    GuiSpeedCtr=__SPEEDUP;
    if (__GmLeft.cState) {
        cCoor = 0;
    }
    if(cNBlock==1)
    {
        cL = 1;
        cR = 1;
        //GuiTpusle_LR = 0;    //100
        if(GucFangXiang == GucDirTemp)
        {
           //GucYiBaiBa=1;
           GuiTpusle_LR = SPURT_TURN_RR_AND_LL;//13000
           GuiTpusle_S  = 0;
           if(GucDirTemp==2 ){GuiTpusle_LR_r=0;W_l=0;}//zuojiezuo
           if(GucDirTemp== 6 ){ GuiTpusle_LR_l=0;W_r=0;}//youjieyou
        }
        else
          
        {
           GuiTpusle_LR = SPURT_TURN_RL_AND_LR;
           GuiTpusle_S  = 0;
          // mouseStop();while(1);
           if(GucDirTemp==2 ){GuiTpusle_LR_r=0;W_l=0;}//zuojieyou
            if(GucDirTemp== 6 ){ GuiTpusle_LR_l=0;W_r=0;}//youjiezuo
           
        }

        __GiMaxSpeed = g_spurt_params.min_speed;//120
    }
    else
	{
        GuiTpusle_LR = 0;
        GuiTpusle_S  = 0;
        __GiMaxSpeed = g_spurt_params.min_speed;
    }
    GucFangXiang = GucDirTemp;
    if(((GmcMouse.cX==7)&&(GmcMouse.cY==7))|| 
         ((GmcMouse.cX==8)&&(GmcMouse.cY==8))||
         ((GmcMouse.cX==7)&&(GmcMouse.cY==8))||
           ((GmcMouse.cX==8)&&(GmcMouse.cY==7)))
    {
       cL = 0;
       cR = 0;
       GuiTpusle_LR = 0;
       GuiTpusle_S  = 0;
    }
    if((__GucMouseState==__TURNRIGHT)||(__GucMouseState==__TURNLEFT))
    {
        __GmLeft.uiPulseCtr = 20000;       //1182(34mm)
        __GmRight.uiPulseCtr = 20000;

    }
    
    cB=cNBlock;
    __GucMouseState   = __GOAHEAD;
   // __GiMaxSpeed      =   25;
    __GmRight.uiPulse = __GmRight.uiPulse + cNBlock * g_motion_params.one_block ;
    __GmLeft.uiPulse  = __GmLeft.uiPulse  + cNBlock * g_motion_params.one_block ;
    __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
    
      if(cNBlock > 5)
    {
        __GiMaxSpeed = g_spurt_params.max_speed;//450
    }
    else if(cNBlock == 5)
    {
        __GiMaxSpeed = g_spurt_params.speed_level1;//350
    }
    else if(cNBlock == 4)
    {
        __GiMaxSpeed = g_spurt_params.speed_level2;//300
    }
    else if(cNBlock == 3)
    {
        __GiMaxSpeed = g_spurt_params.speed_level3;//300
    }
    else if(cNBlock == 2)
    {
        __GiMaxSpeed = g_spurt_params.min_speed;//180
    }
    else;
    
    while (__GmLeft.cState != __MOTORSTOP)
    {
       
        if (__GmLeft.uiPulseCtr >= g_motion_params.one_block) 
        {                          /*  判断是否走完一格            */
            __GmLeft.uiPulse    -= g_motion_params.one_block;
            __GmLeft.uiPulseCtr -= g_motion_params.one_block;
            if (cCoor) {
                cNBlock--;
                if(cNBlock==0)
                   goto End;
                if(cNBlock<cB-1)//给回速一个时间
                  GuiSpeedCtr=__SPEEDUP;
            } else {
                cCoor = 1;
            }
        }
        
        if (__GmRight.uiPulseCtr >= g_motion_params.one_block) {                     /*  判断是否走完一格            */
            __GmRight.uiPulse    -= g_motion_params.one_block;
            __GmRight.uiPulseCtr -= g_motion_params.one_block;
        }
        if (cNBlock < 2) {
          if(__GmSPID.sFeedBack>150){
              GuiSpeedCtr= 3;
             __GmSPID.sRef=g_spurt_params.min_speed;
          }
          if (cL) 
          {                                                       /*  是否允许检测左边            */
            if (ucIRCheck[2]<GusDistance_L_Far)             /*  左边有支路，跳出程序        */
            {                 
                __GmRight.uiPulse = __GmRight.uiPulseCtr  + 15200  - GuiTpusle_LR - GuiTpusle_LR_l;    //3094(89mm)  SPURT_TURN_L_BEFORE  17300
                __GmLeft.uiPulse  = __GmLeft.uiPulseCtr   + 15200  - GuiTpusle_LR - GuiTpusle_LR_l;               
                while (ucIRCheck[2]<GusDistance_L_Far) 
                {
                    
                    if ((__GmLeft.uiPulseCtr + 100) > __GmLeft.uiPulse) 
                    {
                        goto End;
                    }
                }
            }
            } else {                                                    /*  左边有墙时开始允许检测左边  */
                if (ucIRCheck[2]>GusDistance_L_Far) {
                    cL = 1;
                }
            }
         if (cR) 
            {                                                       /*  是否允许检测右边            */
            if (ucIRCheck[3]<GusDistance_R_Far)               /*  右边有支路，跳出程序        */
            {                
                __GmRight.uiPulse  = __GmRight.uiPulseCtr + 18500- GuiTpusle_LR - GuiTpusle_LR_r;    //SPURT_TURN_R_BEFORE
                __GmLeft.uiPulse   = __GmLeft.uiPulseCtr  + 18500- GuiTpusle_LR - GuiTpusle_LR_r;
                while (ucIRCheck[3]<GusDistance_R_Far) 
                {
                    
                    if ((__GmLeft.uiPulseCtr + 100) > __GmLeft.uiPulse) 
                    {
                        goto End;
                    }
                }
            }
            } else {
                if (ucIRCheck[3]>GusDistance_R_Far) {                   /*  右边有墙时开始允许检测右边  */
                    cR = 1;
                }
            }
        }
   }
    /*
     *  设定运行任务，让电脑鼠走到支路的中心位置
     */
End:     ;//GuiSpeedCtr= 3;
         //__GmSPID.sRef=23;
}



void mouseStop(void)
{   
  __GmSPID.sRef=0;
  __GmWPID.sRef=0;
  GuiSpeedCtr=5;  
}
/****************************************************************************************************
** Function name:       mouseTurnright
** Descriptions:        右转
** input parameters:    无
** output parameters:   无
** Returned value:      无         按步数转弯
*********************************************************************************************************/

void AmouseTurnright(void)
{  
static int ir=0;   
 
   //while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
  // while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
   GW=0;
   time=0;   
   __GucMouseState   = __TURNRIGHT; 
   __GmRight.cState =__MOTORRUN;       
   __GmLeft.cState  =__MOTORRUN;
   GucMouseDir     = (GucMouseDir + 2) % 8;                            /*  方向标记                    */
  
  
   
   piancha_r = (leftdis - 77)/10;
   if(leftdis > 137){piancha_r = 0;}
   if(piancha_r > 2){piancha_r = 2;}
   if(piancha_r < -2){piancha_r = -2;}
   
   __GmSPID.sRef= 40;
   __GmWPID.sRef=-25;//-90//-85
    while(1)
   {
      
       if(GW>2402000)//87000.92000.93000   96000.SEARCH_TURN_R_ANGLES
       {
         break;
       } 
      
   }
   ir++;
  //if(ir==1){ mouseStop(); while(1);}

   __GmWPID.sRef=0;     
  __GucMouseState   = __GOAHEAD;
   GuiSpeedCtr=3;
   
   __GmLeft.uiPulse  = 6500;//- piancha_r*2637.5;      //12000.SEARCH_TURN_R_AFTER  800
	 __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse = 6500;//- piancha_r*2637.5;              //SEARCH_TURN_R_AFTER  800
   __GmRight.uiPulseCtr=0;
   
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);//200
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);//200
   
   __GucMouseState   = __TURNRIGHT;
   
  //if(ir==2){ mouseStop(); while(1);} 
  //if(ir==1){ mouseStop(); while(1);}
   // mouseStop();      while(1);           
     
     
    GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;

}

void AmouseTurnrightyuandi(void)
{
  __GucMouseState   = __TURNRIGHT; 
   __GmRight.cState =__MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  =__MOTORRUN;
   GucMouseDir     = (GucMouseDir + 2) % 8;                            /*  方向标记                    */
   GuiSpeedCtr=3;
__GmSPID.sRef=30;
  __GmLeft.uiPulse =8500;           //7700
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =8500;            
   __GmRight.uiPulseCtr=0;
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
  __GmSPID.sRef=0;
     while(1)
   {
     __GmWPID.sRef=-4; 
       if(jiao>90)      //315000
       {
         break;
       }                        
   }
   

    __GmWPID.sRef=0; 
   
 __GmSPID.sRef=50;
  
   __GucMouseState   = __GOAHEAD;
   
   //piancha_r=0;
  // GuiSpeedCtr=3;
   __GmLeft.uiPulse =16000;    //9000          
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =16000;           
   __GmRight.uiPulseCtr=0;
  while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
  while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
   //Continuous=1;
  zhixianjuli=0;
  bianmaqijiaodu = bianmaqijiaodu + 1.571;

   __GucMouseState   = __TURNRIGHT;
   
//mouseStop();while(1);
    
   GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;

  

}


//mansu


/*********************************************************************************************************
** Function name:       mouseTurnleft
** Descriptions:        左转
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void  AmouseTurnleft(void)
{
static int il=0;
  
  
  piancha_l = (rightdis - 95)/10;
   if(rightdis>177){piancha_l = 0;}//左转右边没墙
   if(piancha_l > 2){piancha_l = 2;}
    if(piancha_l < -2){piancha_l = -2;}

   //while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   //while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
   time=0;   
   __GucMouseState   = __TURNLEFT; 
   __GmRight.cState = __MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  = __MOTORRUN;
   GucMouseDir     = (GucMouseDir + 6) % 8;                            /*  方向标记                    */
             
   __GmSPID.sRef=40;           ///120//150
   __GmWPID.sRef=25;//70//90      
   GW=0;
    while(1)
   {
		    //W=A;
       if(GW>2267000) //88000.87000..97800.SEARCH_TURN_L_ANGLES
       {
         break;
       } 
      
   }
   il++;

   //if(il==1){ mouseStop(); while(1);}     
   __GmWPID.sRef=0; 
   __GucMouseState   = __GOAHEAD;
 
   GuiSpeedCtr=3;
     __GmLeft.uiPulse = 8000;//- piancha_l*2637.5;     //16500  SEARCH_TURN_L_AFTER
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse = 8000;//- piancha_l*2637.5;           //SEARCH_TURN_L_AFTER 
   __GmRight.uiPulseCtr=0;

             
              
 
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
   

   __GucMouseState   = __TURNLEFT;
   
  //if(il==1){mouseStop();  while(1);  }        
   
   
   
   GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;

   
}

void AmouseTurnleftyuandi(void)
{
   time=0;   
   __GucMouseState   = __TURNLEFT; 
   __GmRight.cState = __MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  = __MOTORRUN;
   GucMouseDir     = (GucMouseDir + 6) % 8;                            /*  方向标记                    */
             

   __GmWPID.sRef=80;//70
   GW=0;
    while(1)
   {
       W=(float)GW*5121/4096/2;
       if(W>86000)   
       {
         break;
       } 
      
   }
   __GmWPID.sRef=0; 
  //__GmWPID.sRef=0; 
    __GucMouseState   = __GOAHEAD;
  __GmSPID.sRef=80;
   GuiSpeedCtr=3;
   __GmLeft.uiPulse =2000;           
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =2000;           
   __GmRight.uiPulseCtr=0;
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
    

   GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;

}
 
//mansu



void ZEROcorrect(void)
{
static int il=0; 
   __GmRight.cState = __MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  = __MOTORRUN;
   __GmSPID.sRef=0;           ///120//150
   __GmWPID.sRef=95;//70//90
   GW=0;
    while(1)
   {
       W=(float)GW*5121/4096/2;
       if(W>82000) //81200//  80200 79200 78700 78900 //79000 79500 80000
       {
         break;
       } 
      
   }
   il++;
   __GmWPID.sRef=0;
 delay_ms(5);delay_ms(5);delay_ms(5);delay_ms(5);
 GW=0;
 __GmWPID.sRef=-95;
  GW=0;
  while(1)
   {
       W=(float)GW*5121/4096/2;
       if(W>82000) //81200//  80200 79200 78700 78900 //79000 79500 80000
       {
         break;
       } 
      
   }
 //if(il==2){ mouseStop(); while(1);}     
   __GmWPID.sRef=0; 
   __GucMouseState   = __GOAHEAD;
 
   GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;

}

/*********************************************************************************************************
** Function name:       mouseTurnleft
** Descriptions:        左转7
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void AmouseTurnright_C(void)
{
  static int q=0;
  q++;
  while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
   GW=0;
   time=0;   
   __GucMouseState   = __TURNRIGHT; 
   __GmRight.cState =__MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  =__MOTORRUN;
   GucMouseDir     = (GucMouseDir + 2) % 8;                            /*  方向标记                    */
   piancha_r = (leftdis - 90)/10;
   if(leftdis > 153){piancha_r = 0;} 
   if(piancha_r > 2){piancha_r = 2;}
   if(piancha_r < -2){piancha_r = -2;}
   __GmSPID.sRef= 70; //260   215
   __GmWPID.sRef= -45;  //160  135

    while(1)
   {
       
       if(GW>1306000)//81400 //82400 84400   SPURT_TURN_R_ANGLES
       {
         break;
       } 
      
   }
   
  //if(q==2){ mouseStop(); while(1);}
   __GmWPID.sRef=0;     
   __GucMouseState   = __GOAHEAD;
   GuiSpeedCtr=3;
   __GmLeft.uiPulse =1200;//- piancha_r*2637.5;    //9000        SPURT_TURN_R_AFTER   
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =120;//- piancha_r*2637.5;           
   __GmRight.uiPulseCtr=0;
  while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
  while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
  //if(i==6)
  //{
    //mouseStop();
    //while(1);
  //}
   __GucMouseState   = __TURNRIGHT;
  //if(q==1){mouseStop();while(1);}
//   mouseStop();
//    while(1);  
    
   GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;
  //mouseStop();
    //while(1);
    //if(i==)
    //{
      //mouseStop();
      //while(1);
    //}
   
}
/*********************************************************************************************************
** Function name:       mouseTurnleft
** Descriptions:        左转
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/




void AmouseTurnleft_C(void)
{static int j=0;
   j++;
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
   time=0;  
    piancha_l = (rightdis - 90)/10;
   if(rightdis>155){piancha_l = 0;}//左转右边没墙
   if(piancha_l > 2){piancha_l = 2;}
    if(piancha_l < -2){piancha_l = -2;}
   
   __GucMouseState   = __TURNLEFT; 
   __GmRight.cState = __MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  = __MOTORRUN;
   GucMouseDir     = (GucMouseDir + 6) % 8;                             /*  方向标记                    */
             
   __GmSPID.sRef=70;           //260   215          135    280
   __GmWPID.sRef=45;//70       //160    135          95    170
   GW=0;
    while(1)
   {
       
       if(GW>1378000)//81400 //82400 84400   SPURT_TURN_L_ANGLES
       {
         break;
       } 
      
   }
  //if(j==2){ mouseStop();while(1);}
   __GmWPID.sRef=0; 
   __GucMouseState   = __GOAHEAD;
 
   GuiSpeedCtr=3;
   __GmLeft.uiPulse =3000;//- piancha_l*2637.5;             //7700 SPURT_TURN_L_AFTER
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =3000;//- piancha_l*2637.5;              
   __GmRight.uiPulseCtr=0;
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
   
  // mouseStop();
    //while(1);  
   __GucMouseState   = __TURNLEFT;
   
//   mouseStop();
//    while(1);  
   
   
   GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;
    //if(j==5)
    //{
      //mouseStop();
      //while(1); 
    //}
   
}

void AmouseTurnright_Y(void)
{  
GW=0;
   time=0;   
   
    /*   __GucMouseState   = __GOAHEAD;
       
  __GmLeft.uiPulse =15000;          //7700//15500
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =15000;            
   __GmRight.uiPulseCtr=0;

   __GmRight.cState = __MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  = __MOTORRUN;
 
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);*/
   __GucMouseState   = __TURNRIGHT; 
   __GmRight.cState =__MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  =__MOTORRUN;
   GucMouseDir     = (GucMouseDir + 2) % 8;                            /*  方向标记                    */
   
   __GmSPID.sRef=0;
   __GmWPID.sRef=-80;
    while(1)
   {
       W=(float)GW*5121/4096/2;
       if(W>92600)   
       {
         break;
       } 
      
   }
    
   __GmWPID.sRef=0;  
   __GmSPID.sRef=120;
   __GucMouseState   = __GOAHEAD;
 
   GuiSpeedCtr=3;
   __GmLeft.uiPulse =27000;          //7700//15500
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =27000;            
   __GmRight.uiPulseCtr=0;

              
 
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
//     mouseStop();while(1);
   
      __GucMouseState   = __TURNRIGHT;
   //   mouseStop();while(1);
  GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;
}
/*********************************************************************************************************
** Function name:       mouseTurnleft
** Descriptions:        左转
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void AmouseTurnleft_Y(void)
{
  time=0;   
  /*   __GucMouseState   = __GOAHEAD;
  __GmLeft.uiPulse =15000;          //7700//15500
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =15000;            
   __GmRight.uiPulseCtr=0;

   __GmRight.cState = __MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  = __MOTORRUN;
 
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
  
  */
   __GucMouseState   = __TURNLEFT; 
   __GmRight.cState = __MOTORRUN;        //得加电脑鼠状态
   __GmLeft.cState  = __MOTORRUN;
   GucMouseDir     = (GucMouseDir + 6) % 8;                            /*  方向标记                    */
             

   __GmWPID.sRef=80;//70
   GW=0;
    while(1)
   {
       W=(float)GW*5121/4096/2;
       if(W>90000)   
       {
         break;
       } 
      
   }
   
  
   __GmWPID.sRef=0; 
   __GmSPID.sRef=120;
   __GucMouseState   = __GOAHEAD;
 
   GuiSpeedCtr=3;
   __GmLeft.uiPulse =25000;          //7700//15500
   __GmLeft.uiPulseCtr=0;
   __GmRight.uiPulse =25000;            
   __GmRight.uiPulseCtr=0;

              
 
   while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);
   while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);
   

   __GucMouseState   = __TURNLEFT;
   // mouseStop();while(1);
   GuiSpeedCtr=__SPEEDUP;
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;
}




void onestep(void)
{
     __GmSPID.sRef=120; 
   //  __GucMouseState   = __GOAHEAD;
    __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
     __GmRight.uiPulse =6000;             
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse =6000;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse); 
//     mouseStop();
//     while(1);
   
}

void onestep1(void)
{
  __GmSPID.sRef=120; 
  __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
     __GmRight.uiPulse =35000;  // 75000          
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse =35000;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse); 
}
void onestep2(void)
{
  __GmSPID.sRef=120;
  __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
     __GmRight.uiPulse =12000;          
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse =12000;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse); 
}


void onestep3(void)
{
  __GmSPID.sRef=25;
  __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
     __GmRight.uiPulse =2000;             
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse  =2000;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse); 
}
/*********************************************************************************************************
** Function name:       mouseTurnback
** Descriptions:        根据前方近距，旋转180度
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void AmouseTurnback1(void)
 { 
  if(GucFrontNear)
  {
      __GmSPID.sRef=100;//120
      while((ucIRCheck[0]<GusDistance_FL_Near)||(ucIRCheck[1]<GusDistance_FR_Near));
     __GmRight.uiPulse =1000;             
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse = 1000;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);      
  }
  GucFrontNear=0;
  backflag=1;
   __GmSPID.sRef=0; 
 //  mouseStop();
    GW=0;
    time=0;
    __GucMouseState   = __TURNBACK;
    __GmLeft.cState   = __MOTORRUN;
    __GmRight.cState  = __MOTORRUN;
    GucMouseDir = (GucMouseDir + 4) % 8;   
        __GmWPID.sRef=40;//80
	   //mouseStop();
	    //delay_ms(1000);
	  // onestep3(); 
	
 
   while(1)
   {
       if(GW>3050000)  //295000
       {
         break;
       }                        
   }
    //mouseStop();while(1);
    __GmWPID.sRef=0;

   delay_ms(5);
   __GucMouseState   = __GOAHEAD ;
   __GmSPID.sRef=-25;//120
  
    __GmRight.uiPulse =18200;    //23000         
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse = 18200;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);  
   //mouseStop();while(1);
    GuiSpeedCtr=__SPEEDUP;
    
    __GmSPID.sRef=35;//120
  
    __GmRight.uiPulse =0;    //23000         
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse = 0;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);  
     //mouseStop();while(1);
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;

    
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;
}

void AmouseTurnback(void)
{ 

      __GmSPID.sRef=100;//120
    
    __GmLeft.cState   = __MOTORRUN;
    __GmRight.cState  = __MOTORRUN;
      while((ucIRCheck[0]<GusDistance_FL_Near)||(ucIRCheck[1]<GusDistance_FR_Near));
     __GmRight.uiPulse =1000;             
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse = 1000;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);      
  
  GucFrontNear=0;
  backflag=1;
   __GmSPID.sRef=0; 
 //  mouseStop();
    GW=0;
    time=0;
    __GucMouseState   = __TURNBACK;
    __GmLeft.cState   = __MOTORRUN;
    __GmRight.cState  = __MOTORRUN;
    GucMouseDir = (GucMouseDir + 4) % 8;    
        __GmWPID.sRef=80;//80
 
   while(1)
   {
       if(GW>287000)  //295000
       {
         break;
       }                        
   }
//mouseStop();while(1);
    __GmWPID.sRef=0;

   delay_ms(5);
   __GucMouseState   = __GOAHEAD ;
   __GmSPID.sRef=-40;//120
  
    __GmRight.uiPulse =3000;    //23000         
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse = 3000;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);  

    GuiSpeedCtr=__SPEEDUP;
    
    __GmSPID.sRef=150;//120
  
    __GmRight.uiPulse =6000;    //23000         
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse = 6000;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);  

    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;

    
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;
}

void AmouseTurnbackqi(void)
{ 

      __GmSPID.sRef=20;
      while((ucIRCheck[0]<GusDistance_FL_Near)||(ucIRCheck[1]<GusDistance_FR_Near));
     __GmRight.uiPulse =50; 
     
     __GmRight.uiPulseCtr=0;
     __GmLeft.uiPulse = 50;
     __GmLeft.uiPulseCtr=0;
     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);      
  
  GucFrontNear=0;
  backflag=1;
   __GmSPID.sRef=0; 
 //  mouseStop();
    GW=0;
    time=0;
    __GucMouseState   = __TURNBACK;
    __GmLeft.cState   = __MOTORRUN;
    __GmRight.cState  = __MOTORRUN;
    GucMouseDir = (GucMouseDir + 4) % 8;    
        __GmWPID.sRef=40;
  
   while(1)
   {
       if(GW>3120000)  
       {
         break;
       }                        
   }
   __GmWPID.sRef = 0;                             
//    mouseStop();
	  
    __GucMouseState = __GOBACK;
    __GmSPID.sRef = -25;
    __GmRight.uiPulse =7000;     //4000              
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulse =7000;
    __GmLeft.uiPulseCtr = 0;
    __GmRight.cState = __MOTORRUN;       
    __GmLeft.cState  = __MOTORRUN;
    while ((__GmRight.uiPulseCtr + 200) <= __GmRight.uiPulse);    
    while ((__GmLeft.uiPulseCtr + 200)  <= __GmLeft.uiPulse);    
   // mouseStop();while(1);
    
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;

    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;               
    __GmLeft.uiPulseCtr = 0;               


}

void AmouseTurnback_H(void)
{ 
	
//  static int i=0;
//  i++;
//  //if(i==5){mouseStop();while(1);}
//   if(GucFrontNear)
//  {    
//      __GmSPID.sRef=40;
//      while((ucIRCheck[0]<GusDistance_FL_Near)||(ucIRCheck[1]<GusDistance_FR_Near));
//     __GmRight.uiPulse =300;             
//     __GmRight.uiPulseCtr=0;
//     __GmLeft.uiPulse =300;
//     __GmLeft.uiPulseCtr=0;
//         __GmLeft.cState   = __MOTORRUN;
//    __GmRight.cState  = __MOTORRUN;
//     while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse);    
//     while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse);      
// }
  
  backflag=1;
   __GmSPID.sRef=0; 
   mouseStop();
    GW=0;
    time=0;
    __GucMouseState   = __TURNBACK;

    __GmLeft.cState   = __MOTORRUN;
    __GmRight.cState  = __MOTORRUN;
    GucMouseDir = (GucMouseDir + 4) % 8;    
        __GmWPID.sRef= 40;
  
   while(1)
   {
       if(GW>3255000)      //277000.
       {
         break;
       }                        
   }
   
   __GmWPID.sRef = 0;      
//   mouseStop();while(1);  
   //mouseStop();//while(1);
   // __GucMouseState = __GOBACK;
   
    __GmSPID.sRef = -25;
    __GmRight.uiPulse = 8700; //12000                 
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulse = 8700;
    __GmLeft.uiPulseCtr = 0;
    while ((__GmRight.uiPulseCtr + 200) <= __GmRight.uiPulse);    
    while ((__GmLeft.uiPulseCtr + 200)  <= __GmLeft.uiPulse);    
  
   //mouseStop();while(1);
   // __GucMouseState = __GOAHEAD;
    delay_ms(5);
    
   // GuiSpeedCtr = __SPEEDUP;
    __GmSPID.sRef = 25;                         
    __GucMouseState = __GOAHEAD;
    __GmRight.uiPulse = 3000;   //   //9000            
    __GmRight.uiPulseCtr = 0;  
    __GmLeft.uiPulse = 3000;    //9000                  
    __GmLeft.uiPulseCtr = 0;
    while ((__GmRight.uiPulseCtr + 200 ) <= __GmRight.uiPulse);    
    while ((__GmLeft.uiPulseCtr + 200 ) <= __GmLeft.uiPulse);    
 
		
    __GmRight.cState = __MOTORSTOP;       
    __GmLeft.cState  = __MOTORSTOP;
    __GmRight.sSpeed = 0;
    __rightMotorContr();
    __GmLeft.sSpeed = 0;
    __leftMotorContr();
    __GmRight.uiPulseCtr = 0;
    __GmLeft.uiPulseCtr = 0;
}

static float w = 0;
static float w1 = 0;
static u16 lala=1;
static float gyro_0=0;
void voltageDetect(void)
{
    if(lala == 1)
    {
        gyro_0 = s_auto_zero_gyro;
        Angle_TLY_Average = s_auto_zero_gyro;
        w = ((Angle_TLY_Average - gyro_0)+w1)*0.5*1055*3300/(4096*5.99*360);//3.96为系统参数
        jiao += w*0.001;
        w1 = Angle_TLY_Average - gyro_0;
        lala = 0;
    }
    else
    {
        w = ((Angle_TLY_Average - gyro_0)+w1)*0.5*1055*3300/(4096*5.99*360);//3.96为系统参数
        jiao += w*0.001;
        w1 = Angle_TLY_Average - gyro_0;}   
        if(after_turn){jiao = angle_temp - jiao; after_turn = 0;angle_temp = 0;
        //if(((jiao<(angle_temp+10))&&(jiao>(angle_temp-10)))&&(after_turn)){jiao = jiao - angle_temp; after_turn=0;angle_temp=0;}
    }
}

void voltageDetect1(void)
{
  u16 w;
	w = GetData(0x47);
  w-=2;	
		if(w < 0)
	{
		GW -= w/16.4;  //16.4是陀螺仪的灵敏度
}
	else 
	{
		GW += w/16.4;
	}
	
	
//  if(Angle_TLY_Average>=voltageDetectRef)
//  {
//     w= Angle_TLY_Average - voltageDetectRef;
//  }
//  else
//  {
//     w= voltageDetectRef - Angle_TLY_Average;
//  }
//  GW=GW+w;
}


/*********************************************************************************************************
** Function name:       mazeSearch
** Descriptions:        前进N格
** input parameters:    iNblock: 前进的格数
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
static int16_t    GuiTpusle_LR_l                     = 0;
static int16_t    GuiTpusle_LR_r                      = 0; 
void mazeSearch(void)                  
{   
    int8_t  cL = 0, cR = 0, cCoor = 1;
   
    if (__GmLeft.cState)//如果左电机运动，cCoor=0
    {
        cCoor = 0;
    }
    if((__GucMouseState==__TURNRIGHT)||(__GucMouseState==__TURNLEFT))
    {
        __GmLeft.uiPulseCtr =20000;//30000
        __GmRight.uiPulseCtr =20000;  //为什么给30000，可能是左转右转之后电机脉冲计数不一样，为了统一脉冲计数？
			//printf("1");
        cL = 1;
        cR = 1;
        if(((__GucDistance[__FRONTR]!=0)&&(__GucDistance[__FRONTL]!=0))||((__GucDistance[ __LEFT] & 0x01) == 0)||((__GucDistance[__RIGHT] & 0x01) == 0))//前面有墙或者左右没墙
        {
            if((__GucDistance[__FRONTR]!=0)&&(__GucDistance[__FRONTL]!=0))//前方有墙
            {
                GuiTpusle_LR =16000;//16000 补充脉冲是干嘛的
                if((__GucMouseState==__TURNRIGHT)&&((__GucDistance[ __LEFT] & 0x01) == 0)){GuiTpusle_LR_l=-1500;W_l=0;}//LR 
                if((__GucMouseState==__TURNRIGHT)&&((__GucDistance[__RIGHT] & 0x01) == 0)){GuiTpusle_LR_r=0;W_r=0;}
                if((__GucMouseState==__TURNLEFT)&&((__GucDistance[ __LEFT] & 0x01) == 0)){GuiTpusle_LR_l=0;W_l=0;}//左接左7200
                if((__GucMouseState==__TURNLEFT)&&((__GucDistance[__RIGHT] & 0x01) == 0)){GuiTpusle_LR_r=-500 ;W_r=0;}//1700 700//-1200  
            }
            else
                GuiTpusle_LR =12000;//12000
        }
        else
        {
          GuiTpusle_LR =0; //前面没墙左右没路
        }
    }
    else
    {
      GuiTpusle_LR =0;//不是左转右转
			//printf("2");
    }
    __GucMouseState   = __GOAHEAD;
    __GiMaxSpeed      =   SEARCHSPEED;       
    __GmRight.uiPulse =   MAZETYPE * g_motion_params.one_block;//右电机需要运行的脉冲数
    __GmLeft.uiPulse  =   MAZETYPE * g_motion_params.one_block;
    __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
    GuiSpeedCtr=__SPEEDUP;
    
    while (__GmLeft.cState != __MOTORSTOP) 
    {
       
        if (__GmLeft.uiPulseCtr >= g_motion_params.one_block)
        {                          /*  判断是否走完一格*/
            __GmLeft.uiPulse    -= g_motion_params.one_block;
            __GmLeft.uiPulseCtr -= g_motion_params.one_block;
            if (cCoor) 
            {
                if(((__GucDistance[__FRONTR]!=0)&&(__GucDistance[__FRONTL]!=0))&&(ucIRCheck[2]>GusDistance_L_Far)&&(ucIRCheck[3]>GusDistance_R_Far))//0x01
                {          
                     GucFrontNear=1;//进入死胡同，掉头的标志位
                     goto End;
                }
                __mouseCoorUpdate();                                    /*  更新坐标                    */
            } 
            else 
            {
                cCoor = 1;
            }
        }
        if (__GmRight.uiPulseCtr >= g_motion_params.one_block) /*  判断是否走完一格            */
        {   
            __GmRight.uiPulse    -= g_motion_params.one_block;
            __GmRight.uiPulseCtr -= g_motion_params.one_block;
        }

        if (cL) 
        {                                                       /*  是否允许检测左边            */
            if  ((__GucDistance[__LEFT]  & 0x01)==0)
            {                 /*  左边有支路，跳出程序        */
                __GmRight.uiPulse =  __GmRight.uiPulseCtr +20000  - GuiTpusle_LR - GuiTpusle_LR_l; //27700  SEARCH_TURN_L_BEFORE 没看懂
                __GmLeft.uiPulse  =  __GmLeft.uiPulseCtr  +20000  - GuiTpusle_LR - GuiTpusle_LR_l;//27700   SEARCH_TURN_L_BEFORE
							 // printf("%d\n",(uint32_t)__GmLeft.uiPulse);
                while ((__GucDistance[__LEFT]  & 0x01)==0)
                {
                    if ((__GmLeft.uiPulseCtr + 30) > __GmLeft.uiPulse)//400 
                    {
                        GucFrontNear=0;
                        goto End;
                    }
                }
                __GmRight.uiPulse = MAZETYPE * g_motion_params.one_block;
                __GmLeft.uiPulse  = MAZETYPE * g_motion_params.one_block;
                GuiSpeedCtr=__SPEEDUP;
            }
        } 
        else 
        {                                                        /*  左边有墙时开始允许检测左边  */
            if (ucIRCheck[2]>GusDistance_L_Far) 
            {
                cL = 1; 
            }
        }
        if (cR) 
        {                                                       /*  是否允许检测右边            */
            if ((__GucDistance[__RIGHT]  & 0x01)==0) /*  右边有支路，跳出程序        */
            {             
                __GmRight.uiPulse = __GmRight.uiPulseCtr +21700  - GuiTpusle_LR- GuiTpusle_LR_r; //22500  //SEARCH_TURN_R_BEFORE
                __GmLeft.uiPulse  = __GmLeft.uiPulseCtr  +21700  - GuiTpusle_LR- GuiTpusle_LR_r;//22500   //SEARCH_TURN_R_BEFORE
             //printf("%d\n",__GmRight.uiPulse);
                while ((__GucDistance[__RIGHT]  & 0x01)==0) 
                {
                    if ((__GmLeft.uiPulseCtr + 30) > __GmLeft.uiPulse) //400
                    {
                        GucFrontNear=0;
                        goto End;
                    }
                }
                __GmRight.uiPulse = MAZETYPE * g_motion_params.one_block;
                __GmLeft.uiPulse  = MAZETYPE * g_motion_params.one_block;
                GuiSpeedCtr=__SPEEDUP;
            }
        }
        else 
        {
            if (ucIRCheck[3]>GusDistance_R_Far)
            {
                cR = 1;
            }
        }
    }
End:
    __mouseCoorUpdate();                                            /*  更新坐标                    */
}


/*********************************************************************************************************
** Function name:       __mouseCoorUpdate
** Descriptions:        根据当前方向更新坐标值
** input parameters:    无
** output parameters:   无
** Returned value:      无
*********************************************************************************************************/
void __mouseCoorUpdate (void)
{

    switch (GucMouseDir) {

    case 0://前方
        GmcMouse.cY++;
        break;

    case 2://右方
        GmcMouse.cX++;
      
        break;

    case 4://后方
        GmcMouse.cY--;
        break;

    case 6://左方
        GmcMouse.cX--;
      
        break;

    default:
        break;
    }
    __wallCheck();
    __mazeInfDebug ();
   
  // if(map==1)
  // {
  //   map=0;
     //uart_sendchar(GmcMouse.cX,GmcMouse.cY);
    // Sendmap();
  // }
    
  
    
}



void __mazeInfDebug (void)
{
    /*
     *  显示方向
     */
    switch (GucMouseDir) {
        
    case 0:
        //zlg7289Download(2, 3, 0, 0x47);                                /*  向前，用F表示               */
        break;
        
    case 2:
        //zlg7289Download(2, 3, 0, 0x77);                                /*  向右，用R表示               */
        break;
        
    case 4:
        //zlg7289Download(2, 3, 0, 0x1f);                                /*  向后，用b表示               */
        break;
        
    case 6:
        //zlg7289Download(2, 3, 0, 0x0e);                                /*  向左，用L表示               */
        break;
        
    default :
        //zlg7289Download(2, 3, 0, 0x4f);                                /*  错误，用E表示               */
        break;
    }
    /*
     *  显示坐标
     */
    //zlg7289Download(1, 0, 0, GmcMouse.cX / 10);
    //zlg7289Download(1, 1, 0, GmcMouse.cX % 10);
    //zlg7289Download(1, 6, 0, GmcMouse.cY / 10);
    //zlg7289Download(1, 7, 0, GmcMouse.cY % 10);
}

/*********************************************************************************************************
** Function name:       __wallCheck
** Descriptions:        根据传感器检测结果判断是否存在墙壁
** input parameters:    无
** output parameters:   无
** Returned value:      cValue: 低三位从左到右一次代表左前右。1为有墙，0为没墙。
*********************************************************************************************************/
void __wallCheck (void)
{
    uint8_t  ucMap = 0; //绝对坐标？
    uint8_t  uctemp = 0;//坐标点的墙壁信息
    ucMap |= MOUSEWAY_B;//为什么先或上后方的绝对坐标
    
    if (ucIRCheck[2]>GusDistance_L_Far)//左边有挡板，但是距离较远
    {
        ucMap &= ~MOUSEWAY_L;          //相对方向的左边有墙，并却转换成绝对坐标
        uctemp |= 0x06;
    }
    else 
    {
        ucMap |=MOUSEWAY_L;         //相对方向的左边无墙，并却转换成绝对坐标   
    }
    
    if ((ucIRCheck[0]>GusDistance_FL_Far)&&(ucIRCheck[1]>GusDistance_FR_Far)) 
    {
        ucMap &= ~MOUSEWAY_F;
        uctemp |= 0x40;
        //mouseStop();
           //while(1);
    }
    else 
    {
        ucMap |=  MOUSEWAY_F;
    }
    if (ucIRCheck[3]>GusDistance_R_Far) 
    {
        ucMap &= ~MOUSEWAY_R;
        uctemp |= 0x30;
    }else {
        ucMap |=  MOUSEWAY_R;
    }
    {
        static MazeMaps maps;

        memcpy(maps.search, GucMapBlock, sizeof(maps.search));
        memcpy(maps.flood, GucMapBlock1, sizeof(maps.flood));

        maze_maps_apply_cell(&maps, GmcMouse.cX, GmcMouse.cY, ucMap);

        memcpy(GucMapBlock, maps.search, sizeof(GucMapBlock));
        memcpy(GucMapBlock1, maps.flood, sizeof(GucMapBlock1));
        GucMapBlock0[(uint8_t)GmcMouse.cX][(uint8_t)GmcMouse.cY] = maps.observed[(uint8_t)GmcMouse.cX][(uint8_t)GmcMouse.cY];
    }

    //zlg7289Download(2, 2, 0, uctemp);
 
}

uint8_t  DenggaoCheck (void)//搜索中制作等高图stop，原地转弯判断
{
  if((__GucDistance[__FRONT])&&(__GucDistance[ __LEFT] & 0x01)&&(__GucDistance[__RIGHT] & 0x01)){
        return(true);
    }else {
        return(false);
    }
}

uint8_t  PulseCtrCheck (void)////搜索中制作等高图stop，已走步数判断
{
  if(__GmLeft.uiPulseCtr  > (__GmLeft.uiPulse+15000)){
        return(true);
    }else {
        return(false);
    }
}

float ADCmv(int AD)
{
  float mvdianya = 0;
  mvdianya=AD*3300/4096;
  return mvdianya;
}

/*脉冲测试函数*/
  void testEncoder(void)
{
	
		int16_t i = 0;
    
 // __GmSPID.sRef=100;
 // __GmWPID.sRef=0;
    __GmLeft.uiPulseCtr =0;   
    __GmRight.uiPulseCtr =0;
 
    __GucMouseState   =  __GOAHEAD;
    __GiMaxSpeed      =   SEARCHSPEED;

       
    __GmRight.uiPulse =   10 * g_motion_params.one_block;//需要运行的脉冲
    __GmLeft.uiPulse  =   10 * g_motion_params.one_block;

    __GmRight.cState  = __MOTORRUN;  //MOTORRUN在SysTick_Handler函数里
    __GmLeft.cState   = __MOTORRUN;
       GuiSpeedCtr     = __SPEEDUP;
     
    while ((__GmRight.uiPulseCtr+200 ) <= __GmRight.uiPulse)
		{
				i++;
				if(i>10)
				{
						i = 0;
				}
				delay_ms(10);
		}	
    while ((__GmLeft.uiPulseCtr+200 ) <= __GmLeft.uiPulse)
		{
				i++;
				if(i>10)
				{
						i = 0;
				}
				delay_ms(10);
		}
		   // printf("%d\n",(int32_t)__GmRight.uiPulseCtr);   //speedfeedback
		      

    //AmouseTurnleft();
		//wallsave();
		//AmouseTurnback_H();
    mouseStop();
    while(1);
}


/*********************************************************/


void sensorDebug (void)
{
    ////zlg7289Download(2, 0, 0, __GucDistance[__LEFT  ]);//传感器左
    ////zlg7289Download(2, 1, 0, __GucDistance[__FRONTL]);//传感器前左
    ////zlg7289Download(2, 2, 0, __GucDistance[__FRONTR]);//传感器前右    
    ////zlg7289Download(2, 3, 0, __GucDistance[__RIGHT ]);//传感器右
}


void __irCheck (void)
{      
    static uint8_t  ucState = 0;

    switch(ucState)
    {
        case 0:
        {
            ucIRCheck[3] = (ADC_ConvertedValue[3]-Sunlight[3]);
            if((ucIRCheck[3]<0)||(ucIRCheck[3]>35000))
                ucIRCheck[3]=0;          
            GPIO_ResetBits(GPIOC,GPIO_Pin_2); 
            if(ucIRCheck[3]>GusDistance_R_Far)  //右边有墙
            {
                __GucDistance[__RIGHT]  |= 0x01;//0000 0001
            }         
            else
            {
                __GucDistance[__RIGHT]  &= 0xfe;   //1111 1110           
            }

            if(ucIRCheck[3]>GusDistance_R_Mid)
            {
                __GucDistance[__RIGHT]  |= 0x02;//0000 0010
            }

            else
            {
                __GucDistance[__RIGHT]  &= 0xfd; //1111 1101
            }  

            if(ucIRCheck[3]>GusDistance_R_Near)//靠近右墙，用于车姿矫正
            {
                __GucDistance[__RIGHT]  |= 0x04;//0000 0100
            }
            else
            {
                __GucDistance[__RIGHT]  &= 0xfb; //1111 1011
            }           
            Sunlight[0]=0;
            delay_ms(1);          
            Sunlight[0]=ADC_ConvertedValue[0];
            __irSendFreq (1);
            break;
        }

        case 1:
        {
            ucIRCheck[0] = ADC_ConvertedValue[0]-Sunlight[0];
            if((ucIRCheck[0]<0)||(ucIRCheck[0]>30000))
                ucIRCheck[0]=0;               
            GPIO_ResetBits(GPIOA,GPIO_Pin_5);

            if(ucIRCheck[0]>GusDistance_FL_Far)
            {
                __GucDistance[__FRONTL]  |= 0x01;
            }
            else
            {
                __GucDistance[__FRONTL] &= 0xfe;
            }  
            if(ucIRCheck[0]>GusDistance_FL_Near)
            {
                __GucDistance[__FRONTL]  |= 0x02; 
            }
            else
            {
                __GucDistance[__FRONTL]  &= 0xfd;
            }
            Sunlight[1]=0;
            delay_ms(1);          
            Sunlight[1]=ADC_ConvertedValue[1];
            __irSendFreq (2);            
            break;
        }
          
        case 2:
        {
            ucIRCheck[1] = ADC_ConvertedValue[1]-Sunlight[1];
            if((ucIRCheck[1]<0)||(ucIRCheck[1]>30000))
              ucIRCheck[1]=0;              
            GPIO_ResetBits(GPIOC,GPIO_Pin_13);
            if(ucIRCheck[1]>GusDistance_FR_Far)
            {
              __GucDistance[__FRONTR]  |= 0x01;
            }
            else
            {
               __GucDistance[__FRONTR] &= 0xfe;
            } 

            if(ucIRCheck[1]>GusDistance_FL_Near)
            {
              __GucDistance[__FRONTR]  |= 0x02;
            }
            else
            {
               __GucDistance[__FRONTR]  &= 0xfd;
            }          
            if((ucIRCheck[0]>GusDistance_FL_Far)&&(ucIRCheck[1]<GusDistance_FR_Far))//遮挡0号红外
            {
                GucGoHead =1;
            }
            else if((ucIRCheck[0]<GusDistance_FL_Far)&&(ucIRCheck[1]>GusDistance_FR_Far))//遮挡1号红外
            {
                GucGoHead1 =1;
            }
            else
            {
                GucGoHead =0;
                GucGoHead1 =0;
            }  
            Sunlight[2]=0;
            delay_ms(1);          
            Sunlight[2]=ADC_ConvertedValue[2];
            __irSendFreq (3);  
            break;
        }

        case 3:
        {
            ucIRCheck[2] = ADC_ConvertedValue[2]-Sunlight[2];
            if((ucIRCheck[2]<0)||(ucIRCheck[2]>30000))
                ucIRCheck[2]=0;           
            GPIO_ResetBits(GPIOA,GPIO_Pin_3);
            if(ucIRCheck[2]>GusDistance_L_Far)
            {
                __GucDistance[__LEFT]   |= 0x01;
            }
            else
            {
                __GucDistance[__LEFT]   &= 0xfe;
            }

            if(ucIRCheck[2]>GusDistance_L_Mid)
            {
                __GucDistance[__LEFT]   |= 0x02;
            }
            else
            {
                __GucDistance[__LEFT]   &= 0xfd;
            }

            if(ucIRCheck[2]>GusDistance_L_Near)
            {
                __GucDistance[__LEFT]   |= 0x04;
            }
            else
            {
                __GucDistance[__LEFT]   &= 0xfb;
            }  
            Sunlight[3]=0;
            delay_ms(1);                 
            Sunlight[3]=ADC_ConvertedValue[3];
            __irSendFreq (4);  
            break;
        }
        default: 
          break;
    }  
    ucState = (ucState + 1) % 4;    
}

void mouseGproTest(void)
{
    __GucMouseState   = __TURNLEFT;
    __GmRight.cState  = __MOTORRUN;
    __GmLeft.cState   = __MOTORRUN;
    __GmSPID.sRef=0;
    __GmWPID.sRef=80;

    jiao=0;
    while(1)
    {
       W=(float)jiao;
       if(W>360*5) //原地转5圈，看一下是否是整5圈
       {
         break;
       } 
      
    } 
		//printf("%d\n",(uint16_t)(W));
    angle_temp=1800;
    after_turn=1;
    __GmWPID.sRef=0; 
    __GmSPID.sRef=0;
		//printf("%d\n",(uint16_t)(jiao));
		
    //__GucMouseState = __AFTER;
		//printf("%d\n",(uint16_t)(W));
   //mouseStop();while(1);
		mouseStop();while(1);
}

void low_Battrey_Warning(float Voltage)
{
     float V;
	   V= Voltage;
		  if(V<7.8)
			{
				//GPIO_ToggleBits(GPIOD,GPIO_Pin_11);
			   GPIO_ResetBits(GPIOD,GPIO_Pin_11);
			}
}

























/******************************************/
