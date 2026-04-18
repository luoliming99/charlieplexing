#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "bsp_sys.h"

#define LED_GPIO_PORT              GPIOA
#define LED_GPIO_CLK_ENABLE        {__HAL_RCC_GPIOA_CLK_ENABLE();}

void led_init(void);

#endif

