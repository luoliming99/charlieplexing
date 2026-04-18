#ifndef __BSP_BUTTON_H
#define __BSP_BUTTON_H

#include "bsp_sys.h"

/* 引脚定义 */
#define BTN_PWR_GPIO_PORT           GPIOA
#define BTN_PWR_GPIO_PIN            GPIO_PIN_1
#define BTN_PWR_GPIO_CLK_ENABLE     {__HAL_RCC_GPIOA_CLK_ENABLE();}

#define BUTTON_TICKS_INTERVAL       1	/* ms */
#define BUTTON_DEBOUNCE_TICKS       10	/* MAX 31 */
#define BUTTON_SHORT_TICKS          (300 / BUTTON_TICKS_INTERVAL)
#define BUTTON_LONG_TICKS           (2500 / BUTTON_TICKS_INTERVAL)

#define BUTTON_EVENT_CB(ev)         {if (handle->cb[ev]) handle->cb[ev]((button_t *)handle);}

typedef enum
{
	PRESS_DOWN = 0,
	PRESS_UP,
	SINGLE_CLICK,
	DOUBLE_CLICK,
    TRIPLE_CLICK,
	LONG_PRESS,
	MAX_BUTTON_EVENT,
	NONE_PRESS
} button_event_e;

typedef void (*button_callback)(void *);

typedef struct button_info
{
	uint16_t ticks;
	
    uint8_t  repeat : 4;
	uint8_t  event : 4;
    
    uint8_t  debounce_cnt : 5;  /* 消抖计数 */
	uint8_t  state : 3;

	uint8_t  active_value : 1;  /* 有效电平 */
	uint8_t  button_value : 1;
    uint8_t  single_click : 1;
    uint8_t  double_click : 1;
    uint8_t  triple_click : 1;
    uint8_t  long_press : 1;
    uint8_t  reverse : 2;

	uint8_t  (*read_button_value)(void);
	button_callback  cb[MAX_BUTTON_EVENT];
	struct button_info *next;
} button_t;

void multi_button_init(void);
void button_tick(void);
void button_handler(void);

#endif

