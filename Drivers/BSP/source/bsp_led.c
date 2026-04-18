#include "bsp_led.h"
#include "charlieplexing.h"

void led_set_pin_mode(uint8_t pin, led_pin_mode_e mode)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    switch (pin)
    {
        case 1: GPIO_InitStruct.Pin = GPIO_PIN_0; break;
        case 2: GPIO_InitStruct.Pin = GPIO_PIN_1; break;
        case 3: GPIO_InitStruct.Pin = GPIO_PIN_2; break;
        default: break;
    }
    
    if (mode == LED_PIN_OUTPUT_PP)
    {
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    }
    else if (mode == LED_PIN_OUTPUT_OD)
    {
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    }
    
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(LED_GPIO_PORT, &GPIO_InitStruct);
}

void led_set_pin_val(uint8_t pin, uint8_t val)
{
    switch (pin)
    {
        case 1: pin = GPIO_PIN_0; break;
        case 2: pin = GPIO_PIN_1; break;
        case 3: pin = GPIO_PIN_2; break;
        default: break;
    }
    
    if (val == 0)
    {
        HAL_GPIO_WritePin(LED_GPIO_PORT, pin, GPIO_PIN_RESET);
    }
    else
    {
        HAL_GPIO_WritePin(LED_GPIO_PORT, pin, GPIO_PIN_SET);
    }
}

void led_init(void)
{
    led_ops_t ops;
    
    LED_GPIO_CLK_ENABLE;
    
    ops.set_pin_mode = led_set_pin_mode;
    ops.set_pin_val = led_set_pin_val;
    led_dev_init(&ops);
}


