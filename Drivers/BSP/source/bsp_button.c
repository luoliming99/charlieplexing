#include "bsp_button.h"
#include "string.h"

static button_t *s_head_btn = NULL;

static void button_init(button_t *handle, uint8_t (*read_button_value)(void), uint8_t active_value)
{
	memset(handle, 0, sizeof(button_t));
	handle->event = (uint8_t)NONE_PRESS;
	handle->read_button_value = read_button_value;
	handle->button_value = handle->read_button_value();
	handle->active_value = active_value;
}

static void button_attach(button_t* handle, button_event_e event, button_callback cb)
{
	handle->cb[event] = cb;
}

static int button_register(button_t* handle)
{
	button_t *target = s_head_btn;
    /* 查找是否已经存在 */
	while (target)
    {
		if (target == handle)
        {
            return -1;
        }
		target = target->next;
	}
    /* 头插 */
	handle->next = s_head_btn;
	s_head_btn = handle;
	return 0;
}

static void button_process(button_t *handle)
{
    uint8_t read_gpio_level = handle->read_button_value();

    if (handle->state > 0)
    {
        handle->ticks++;
    }

    /* 按键消抖 */
    if(read_gpio_level != handle->button_value)
    {
        if(++(handle->debounce_cnt) >= BUTTON_DEBOUNCE_TICKS)
        {
            handle->button_value = read_gpio_level;
            handle->debounce_cnt = 0;
        }
    }
    else
    {
        handle->debounce_cnt = 0;
    }

    switch (handle->state)
    {
        case 0:
        {
            if (handle->button_value == handle->active_value)   /* 按键按下 */
            {
                handle->event = (uint8_t)PRESS_DOWN;
                BUTTON_EVENT_CB(PRESS_DOWN);
                handle->ticks = 0;
                handle->repeat = 1;
                handle->state = 1;
            }
            else
            {
                handle->event = (uint8_t)NONE_PRESS;
            }
        }
        break;

        case 1:
        {
            if (handle->button_value != handle->active_value)   /* 按键松开 */
            {
                handle->event = (uint8_t)PRESS_UP;
                BUTTON_EVENT_CB(PRESS_UP);
                handle->ticks = 0;
                handle->state = 2;
            }
            else if (handle->ticks > BUTTON_LONG_TICKS)         /* 按键保持按下 */
            {
                handle->event = (uint8_t)LONG_PRESS;
                BUTTON_EVENT_CB(LONG_PRESS);
                handle->state = 3;
            }
        }
        break;

        case 2:
        {
            if (handle->button_value == handle->active_value)   /* 按键再次按下 */
            {
                handle->event = (uint8_t)PRESS_DOWN;
                BUTTON_EVENT_CB(PRESS_DOWN);
                handle->repeat++;
                handle->ticks = 0;
                handle->state = 1;
            }
            else if (handle->ticks > BUTTON_SHORT_TICKS)        /* 按键松开，但松开的时间超过了短按时长 */
            {
                if(handle->repeat == 1)
                {
                    handle->event = (uint8_t)SINGLE_CLICK;
                    BUTTON_EVENT_CB(SINGLE_CLICK);
                }
                else if (handle->repeat == 2)
                {
                    handle->event = (uint8_t)DOUBLE_CLICK;
                    BUTTON_EVENT_CB(DOUBLE_CLICK);
                }
                else if (handle->repeat == 3)
                {
                    handle->event = (uint8_t)TRIPLE_CLICK;
                    BUTTON_EVENT_CB(TRIPLE_CLICK);
                }
                handle->state = 0;
            }
        }
        break;

        case 3:
        {
            if (handle->button_value != handle->active_value)   /* 等待长按按键松开 */
            {
                handle->event = (uint8_t)PRESS_UP;
                BUTTON_EVENT_CB(PRESS_UP);
                handle->state = 0;
            }
        }
        break;
    }
}

button_t btn_pwr;

static void btn_pwr_single_click(void *btn)
{
    btn_pwr.single_click = 1;
}

static void btn_pwr_double_click(void *btn)
{
    btn_pwr.double_click = 1;
}

static void btn_pwr_triple_click(void *btn)
{
    btn_pwr.triple_click = 1;
}

static void btn_pwr_long_press(void *btn)
{
    btn_pwr.long_press = 1;
}

static uint8_t bnt_pwr_get_value(void)
{
    return HAL_GPIO_ReadPin(BTN_PWR_GPIO_PORT, BTN_PWR_GPIO_PIN);
}

static void power_single_click_handler(void)
{

}

static void power_double_click_handler(void)
{

}

static void power_triple_click_handler(void)
{

}

static void power_long_press_handler(void)
{   
    
}

void multi_button_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

    BTN_PWR_GPIO_CLK_ENABLE;

    GPIO_InitStruct.Pin = BTN_PWR_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BTN_PWR_GPIO_PORT, &GPIO_InitStruct);

	button_init(&btn_pwr, bnt_pwr_get_value, 0);
	button_attach(&btn_pwr, SINGLE_CLICK, btn_pwr_single_click);
	button_attach(&btn_pwr, DOUBLE_CLICK, btn_pwr_double_click);
    button_attach(&btn_pwr, TRIPLE_CLICK, btn_pwr_triple_click);
	button_attach(&btn_pwr, LONG_PRESS, btn_pwr_long_press);
	button_register(&btn_pwr);
}

void button_tick(void)
{
	button_t *target = s_head_btn;

    while (target)
    {
		button_process(target);
        target = target->next;
	}
}

void button_handler(void)
{
    if (btn_pwr.single_click == 1)
    {
        btn_pwr.single_click = 0;
        power_single_click_handler();
    }
    else if (btn_pwr.double_click == 1)
    {
        btn_pwr.double_click = 0;
        power_double_click_handler();
    }
    else if (btn_pwr.triple_click == 1)
    {
        btn_pwr.triple_click = 0;
        power_triple_click_handler();
    }
    else if (btn_pwr.long_press == 1)
    {
        btn_pwr.long_press = 0;
        power_long_press_handler();
    }
}
