#include "bsp_sys.h"
#include "bsp_usart.h"
#include "bsp_led.h"
#include "charlieplexing.h"

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    usart_init(460800);
    delay_init(80);
    
    printf("sysclk=%d,hclk=%d,pclk1=%d,pclk2=%d\r\n",
        HAL_RCC_GetSysClockFreq(), HAL_RCC_GetHCLKFreq(),
        HAL_RCC_GetPCLK1Freq(), HAL_RCC_GetPCLK2Freq());
    
    led_init();
    
    while (1)
    {
        for (uint8_t i = 0; i < LED_NUM; i++)
        {
            led_on(i);
            delay_ms(100);
        }
        for (uint8_t i = 0; i < LED_NUM; i++)
        {
            led_off(LED_NUM - i - 1);
            delay_ms(100);
        }
    }
}

