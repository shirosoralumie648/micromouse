#include "mouse_app.h"

#include <stddef.h>

MouseTask mouse_app_next_task(MouseTask current, const MouseAppInputs *in)
{
    if (in == NULL)
    {
        return current;
    }

    switch (current)
    {
        case MOUSE_TASK_WAIT:
            if (in->start_pressed && (in->left_gate || in->right_gate))
            {
                return MOUSE_TASK_START;
            }
            break;

        case MOUSE_TASK_START:
            if (in->left_gate || in->right_gate)
            {
                return MOUSE_TASK_MAZESEARCH;
            }
            break;

        case MOUSE_TASK_MAZESEARCH:
            if (in->search_finished && in->returned_home)
            {
                return MOUSE_TASK_SPURTL;
            }
            break;

        default:
            break;
    }

    return current;
}

#if defined(STM32F40_41xxx) && defined(USE_STDPERIPH_DRIVER)

#include "main.h"
#include "mouse_debug.h"
#include "mouse_persist.h"

extern uint8_t GucGoHead;
extern uint8_t GucGoHead1;
extern float MouseCar_V;
extern uint16_t ucIRCheck[4];

/* Keep task dumps in one place so serial diagnostics stay consistent. */
static void mouse_app_debug_task(MouseTask task)
{
    mouse_debug_dump_state((uint8_t)task, GmcMouse.cX, GmcMouse.cY, GucMouseDir);
}

static void mouse_app_debug_save_result(bool ok)
{
    MazePersistImage image;

    if (!ok)
    {
        UsartPrintf(USART3, "MAP_SAVE FAIL\r\n");
        return;
    }

    mouse_persist_build_image(&image, GucMapBlock);
    UsartPrintf(USART3, "MAP_SAVE OK CRC=%08lX\r\n", (unsigned long)image.payload_crc);
}

static void mouse_app_debug_load_result(bool ok)
{
    MazePersistImage image;

    if (!ok)
    {
        UsartPrintf(USART3, "MAP_LOAD FAIL\r\n");
        return;
    }

    mouse_persist_build_image(&image, GucMapBlock);
    UsartPrintf(USART3, "MAP_LOAD OK CRC=%08lX\r\n", (unsigned long)image.payload_crc);
    mouse_debug_dump_map(GucMapBlock);
}

static void mouse_app_reset_release_state(uint8_t *start_count, uint8_t *crossway_index)
{
    GucXStart = 0u;
    GucYStart = 0u;
    GucXGoal0 = XDST0;
    GucXGoal1 = XDST1;
    GucYGoal0 = YDST0;
    GucYGoal1 = YDST1;
    GmcMouse.cX = 0;
    GmcMouse.cY = 0;
    GucMouseDir = UP;
    memset(GmcCrossway, 0, sizeof(GmcCrossway));
    floodwall();

    if (start_count != NULL)
    {
        *start_count = 0u;
    }

    if (crossway_index != NULL)
    {
        *crossway_index = 0u;
    }
}

/* Matches the legacy release-mode init order before entering the loop. */
static void mouse_app_release_init(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    delay_init(168);
    usart3_init(9600);
    IR_GPIO_Config();
    Motor12_Init();
    Encoder_Init_TIM2();
    Encoder_Init_TIM3();
    TIM_SetCompare1(TIM1, 0);
    TIM_SetCompare2(TIM1, 0);
    TIM_SetCompare3(TIM1, 0);
    TIM_SetCompare4(TIM1, 0);
    KEY_Init();
    ADC_init();
    LED_Init();
    fan_init(3600, 0);
    TIM_SetCompare3(TIM4, 2000);
    PIDInit();
    open_IR();
    setAutoSensorCalibrate(IS_AUTO_CALIBRATE_SENSOR);
}

/*
 * WAIT owns the operator entry combinations. Some combinations only seed the
 * next phase indirectly, so not every branch goes through mouse_app_next_task.
 */
static MouseTask mouse_app_handle_wait(MouseTask current, uint8_t *start_count)
{
    MouseAppInputs in = { false, false, false, false, false };

    sensorDebug();
    delay_ms(1);

    if (startCheck() == true)
    {
        (*start_count)++;
    }

    in.start_pressed = (*start_count == 1u);
    in.left_gate = (GucGoHead != 0u);
    in.right_gate = (GucGoHead1 != 0u);

    if (in.start_pressed && in.left_gate)
    {
        *start_count = 0;
        delay_ms(2000);
        current = mouse_app_next_task(current, &in);
        mouse_app_debug_task(current);
        delay_ms(100);
        return current;
    }

    if (in.start_pressed && in.right_gate)
    {
        *start_count = 0;
        delay_ms(500);
        current = mouse_app_next_task(current, &in);
        mouse_app_debug_task(current);
        delay_ms(10);
        GPIO_SetBits(GPIOB, GPIO_Pin_13);
        return current;
    }

    if ((*start_count < 5u) && (*start_count >= 3u) && (GucGoHead != 0u))
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_13);
        *start_count = 0;
        delay_ms(2000);
        StartGet();
        delay_ms(100);
        delay_ms(10);
        delay_ms(10);
        delay_ms(10);
        delay_ms(10);
        current = MOUSE_TASK_SPURTL;
        delay_ms(10);
        return current;
    }

    if ((*start_count < 5u) && (*start_count >= 3u) && (GucGoHead1 != 0u))
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_13);
        *start_count = 0;
        if (!wallget())
        {
            return current;
        }
        delay_ms(100);
        StartSave();
        StartGet();
        delay_ms(100);
        delay_ms(10);
        delay_ms(10);
        delay_ms(10);
        delay_ms(10);
        delay_ms(10);
        return current;
    }

    if ((*start_count < 8u) && (*start_count >= 5u) && (GucGoHead != 0u))
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_13);
        *start_count = 0;
        if (!wallget())
        {
            return current;
        }
        delay_ms(100);
        StartGet();
        delay_ms(100);
        delay_ms(10);
        delay_ms(10);
        delay_ms(10);
        delay_ms(10);
        delay_ms(10);
    }

    return current;
}

/* START reshapes the entry corridor before handing control to maze search. */
static MouseTask mouse_app_handle_start(MouseTask current, uint8_t *crossway_index)
{
    uint8_t ucTemp = 0;
    MouseAppInputs in = { false, false, false, false, false };

    mazeSearch();

    if (GucMapBlock[GmcMouse.cX][GmcMouse.cY] & 0x08)
    {
        in.left_gate = true;
        if (MAZETYPE == 16)
        {
            GucXGoal0 = 8;
            GucXGoal1 = 7;
        }
        GucXStart = MAZETYPE - 1;
        GmcMouse.cX = MAZETYPE - 1;
        ucTemp = GmcMouse.cY;
        do
        {
            GucMapBlock[MAZETYPE - 1][ucTemp] = GucMapBlock[0][ucTemp];
            GucMapBlock0[MAZETYPE - 1][ucTemp] = GucMapBlock0[0][ucTemp];
            GucMapBlock0[0][ucTemp] = 0;
            GucMapBlock1[MAZETYPE - 1][ucTemp] = GucMapBlock1[0][ucTemp];
            if (ucTemp > 0)
            {
                GucMapBlock1[MAZETYPE - 2][ucTemp - 1] = 0x1d;
            }
            GucMapBlock1[0][ucTemp + 1] = 0x17;
            GucMapBlock1[1][ucTemp] = 0x1f;
            GucMapBlock[0][ucTemp] = 0x10;
            GucMapBlock[1][ucTemp] = 0x10;
        } while (ucTemp--);
        GucMapBlock1[0][0] = 0x13;
        GucMapBlock1[1][0] = 0x1b;
        GucMapBlock1[MAZETYPE - 2][0] = 0x19;

        GmcCrossway[*crossway_index].cX = MAZETYPE - 1;
        GmcCrossway[*crossway_index].cY = 0;
        (*crossway_index)++;
        current = mouse_app_next_task(MOUSE_TASK_START, &in);
        mouse_app_debug_task(current);
    }

    if (GucMapBlock[GmcMouse.cX][GmcMouse.cY] & 0x02)
    {
        in.left_gate = false;
        in.right_gate = true;
        GmcCrossway[*crossway_index].cX = 0;
        GmcCrossway[*crossway_index].cY = 0;
        (*crossway_index)++;
        current = mouse_app_next_task(MOUSE_TASK_START, &in);
        mouse_app_debug_task(current);
    }

    return current;
}

/* Search completion always saves the discovered map before returning home. */
static MouseTask mouse_app_handle_maze_search(MouseTask current)
{
    MouseAppInputs in = { false, false, false, true, true };

    centralMethodnew();
    goalwall();
    mouseStop();
    delay_ms(300);
    AmouseTurnback1();
    UsartPrintf(USART3, "MAP_SAVE START\r\n");
    if (!wallsave())
    {
        mouse_app_debug_save_result(false);
        mouseStop();
        return MOUSE_TASK_WAIT;
    }
    mouse_app_debug_save_result(true);
    objectGoTo1(GucXStart, GucYStart);
    mouseStop();
    delay_ms(300);
    AmouseTurnbackqi();
    UsartPrintf(USART3, "MAP_SAVE START\r\n");
    if (!wallsave())
    {
        mouse_app_debug_save_result(false);
        mouseStop();
        return MOUSE_TASK_WAIT;
    }
    mouse_app_debug_save_result(true);
    delay_ms(2000);
    mouse_app_debug_task(current);

    return mouse_app_next_task(current, &in);
}

/* SPURT is the only path that emits MAP_LOAD and MAP_DUMP diagnostics today. */
static MouseTask mouse_app_handle_spurt(MouseTask current)
{
    StartGet();
    delay_ms(2000);
    if (GucMapBlock[0][0] == 0x11)
    {
        UsartPrintf(USART3, "MAP_SAVE START\r\n");
        if (!wallsave())
        {
            mouse_app_debug_save_result(false);
            mouseStop();
            return MOUSE_TASK_WAIT;
        }
        mouse_app_debug_save_result(true);
    }
    if (!wallget())
    {
        mouse_app_debug_load_result(false);
        mouseStop();
        return MOUSE_TASK_WAIT;
    }
    mouse_app_debug_load_result(true);
    goalwall();
    UsartPrintf(USART3, "SPURT_START GOAL=%u,%u\r\n", (unsigned)GucXGoal0, (unsigned)GucYGoal0);
    mouse_app_debug_task(MOUSE_TASK_SPURTL);
    mouse_debug_dump_sensors(ucIRCheck, MouseCar_V);
    mouseSpurt_C();
    mouseStop();
    delay_ms(1000);
    onestep3();
    AmouseTurnback1();
    delay_ms(1500);
    objectGoTo1(GucXStart, GucYStart);
    AmouseTurnbackqi();
    delay_ms(100);

    (void)current;
    return MOUSE_TASK_WAIT;
}

int mouse_app_run_release_loop(void)
{
    uint8_t start_count = 0;
    uint8_t crossway_index = 0;
    MouseTask current = MOUSE_TASK_WAIT;
    MouseTask next = MOUSE_TASK_WAIT;

    mouse_app_release_init();
    mouse_app_reset_release_state(&start_count, &crossway_index);

    while (1)
    {
        mouse_runtime_foreground_tick();
        delay_ms(5);

        switch (current)
        {
            case MOUSE_TASK_WAIT:
                next = mouse_app_handle_wait(current, &start_count);
                break;

            case MOUSE_TASK_START:
                next = mouse_app_handle_start(current, &crossway_index);
                break;

            case MOUSE_TASK_MAZESEARCH:
                next = mouse_app_handle_maze_search(current);
                break;

            case MOUSE_TASK_SPURTL:
                next = mouse_app_handle_spurt(current);
                break;

            default:
                next = current;
                break;
        }

        if ((current != MOUSE_TASK_WAIT) && (next == MOUSE_TASK_WAIT))
        {
            mouse_app_reset_release_state(&start_count, &crossway_index);
        }

        current = next;
    }
}

#else

int mouse_app_run_release_loop(void)
{
    /* Host-side builds keep the symbol available but cannot run the board loop. */
    return -1;
}

#endif
