#include "charlieplexing.h"
#include "string.h"

const uint8_t led_logic_pin[LED_NUM][3] = {{1, 2, 3},
                                           {2, 1, 3}, 
                                           {2, 3, 1},
                                           {1, 3, 2}, 
                                           {3, 1, 2},
                                           {3, 2, 1}};

static led_dev_t s_led_dev;
static uint8_t s_init_ok = 0;

int led_dev_init(led_ops_t *ops)
{
    if (ops == NULL)
    {
        return -1;
    }

    if (ops->set_pin_mode == NULL ||
        ops->set_pin_val == NULL)
    {
        return -2;
    }

    s_led_dev.ops = *ops;
    memset(s_led_dev.led_sta, 0, LED_NUM);
    
    s_init_ok = 1;

    return 0;
}

void led_dev_scan(void)
{
    static uint8_t led_id = 0;
    uint8_t i = 0;
    
    if (!s_init_ok)
    {
        return;
    }

    for (i = led_id; i < led_id + LED_NUM; i++)
    {
        if (s_led_dev.led_sta[i % LED_NUM])
        {
            led_id = i % LED_NUM;
            
            s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][0], LED_PIN_OUTPUT_OD);
            s_led_dev.ops.set_pin_val(led_logic_pin[led_id][0], 1);
            
            s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][1], LED_PIN_OUTPUT_OD);
            s_led_dev.ops.set_pin_val(led_logic_pin[led_id][1], 1);
 
            s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][2], LED_PIN_OUTPUT_OD);
            s_led_dev.ops.set_pin_val(led_logic_pin[led_id][2], 1);
            
            s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][0], LED_PIN_OUTPUT_PP);
            s_led_dev.ops.set_pin_val(led_logic_pin[led_id][0], 1);
            
            s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][1], LED_PIN_OUTPUT_PP);
            s_led_dev.ops.set_pin_val(led_logic_pin[led_id][1], 0);
            
            s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][2], LED_PIN_OUTPUT_OD);
            s_led_dev.ops.set_pin_val(led_logic_pin[led_id][2], 1);
            
            led_id = (i + 1) % LED_NUM;
            
            break;
        }
    }
    
    if (i == led_id + LED_NUM)
    {
        led_id = 0;
        
        s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][0], LED_PIN_OUTPUT_OD);
        s_led_dev.ops.set_pin_val(led_logic_pin[led_id][0], 1);
        
        s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][1], LED_PIN_OUTPUT_OD);
        s_led_dev.ops.set_pin_val(led_logic_pin[led_id][1], 1);
        
        s_led_dev.ops.set_pin_mode(led_logic_pin[led_id][2], LED_PIN_OUTPUT_OD);
        s_led_dev.ops.set_pin_val(led_logic_pin[led_id][2], 1);
    }
}

int led_off(uint8_t led_id)
{
    if (led_id >= LED_NUM)
    {
        return -1;
    }
    
    s_led_dev.led_sta[led_id] = 0;
    
    return 0;
}

int led_on(uint8_t led_id)
{
    if (led_id >= LED_NUM)
    {
        return -1;
    }
    
    s_led_dev.led_sta[led_id] = 1;

    return 0;
}

