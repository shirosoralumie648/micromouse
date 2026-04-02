#include "mouse_debug.h"

#include "main.h"

static const char *mouse_debug_task_name(uint8_t task)
{
    switch (task)
    {
        case MOUSE_TASK_WAIT:
            return "WAIT";
        case MOUSE_TASK_START:
            return "START";
        case MOUSE_TASK_MAZESEARCH:
            return "MAZESEARCH";
        case MOUSE_TASK_SPURTL:
            return "SPURTL";
        default:
            return "UNKNOWN";
    }
}

static const char *mouse_debug_dir_name(uint8_t dir)
{
    switch (dir)
    {
        case UP:
            return "UP";
        case RIGHT:
            return "RIGHT";
        case DOWN:
            return "DOWN";
        case LEFT:
            return "LEFT";
        default:
            return "UNKNOWN";
    }
}

void uart_sendchar(unsigned char ch)
{
    while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET)
    {
    }
    USART_SendData(USART3, ch);
}

void SendStr(uint8_t *s)
{
    while (*s != 0u)
    {
        uart_sendchar(*s++);
    }
}

void SendBlook(void)
{
    static const uint8_t string[] = "0123456789abcdef";

    SendStr((uint8_t *)"GucMapBlock[");
    uart_sendchar(string[GmcMouse.cY]);
    SendStr((uint8_t *)"]= ");
    uart_sendchar(string[(GucMapBlock[GmcMouse.cX][GmcMouse.cY] & 0x08u) >> 3]);
    uart_sendchar(string[(GucMapBlock[GmcMouse.cX][GmcMouse.cY] & 0x04u) >> 2]);
    uart_sendchar(string[(GucMapBlock[GmcMouse.cX][GmcMouse.cY] & 0x02u) >> 1]);
    uart_sendchar(string[GucMapBlock[GmcMouse.cX][GmcMouse.cY] & 0x01u]);
    SendStr((uint8_t *)"         ");
}

void Sendmap(void)
{
    static const uint8_t string[] = "0123456789abcdef";

    uart_sendchar(string[GmcMouse.cX]);
    SendStr((uint8_t *)"  ");
    uart_sendchar(string[GmcMouse.cY]);
    SendStr((uint8_t *)"  ");
    uart_sendchar(string[GucMapBlock[GmcMouse.cX][GmcMouse.cY]]);
    SendStr((uint8_t *)"\r\n");
}

void mouse_debug_dump_map(const uint8_t map[MAZETYPE][MAZETYPE])
{
    UsartPrintf(USART3, "MAP_DUMP LEN=%u\r\n", (unsigned)(MAZETYPE * MAZETYPE));
    Usart_SendArray(USART3, (uint8_t *)map, (unsigned short)(MAZETYPE * MAZETYPE));
    UsartPrintf(USART3, "\r\n");
}

void mouse_debug_dump_state(uint8_t task, int8_t x, int8_t y, uint8_t dir)
{
    UsartPrintf(
        USART3,
        "TASK=%s X=%d Y=%d DIR=%s\r\n",
        (char *)mouse_debug_task_name(task),
        (int)x,
        (int)y,
        (char *)mouse_debug_dir_name(dir));
}

void mouse_debug_dump_sensors(const uint16_t ir[4], float battery_v)
{
    UsartPrintf(
        USART3,
        "SENSORS IR=%u,%u,%u,%u VBAT=%.2f\r\n",
        (unsigned)ir[0],
        (unsigned)ir[1],
        (unsigned)ir[2],
        (unsigned)ir[3],
        battery_v);
}
