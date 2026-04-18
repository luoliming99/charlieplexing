#ifndef __CHARLIEPLEXING_H
#define __CHARLIEPLEXING_H

#include "bsp_sys.h"

#define LED_NUM     6

typedef enum
{
    LED_PIN_OUTPUT_PP = 0,
    LED_PIN_OUTPUT_OD,
} led_pin_mode_e;

typedef struct
{
    void (*set_pin_mode)(uint8_t pin, led_pin_mode_e mode);
    void (*set_pin_val)(uint8_t pin, uint8_t val);
} led_ops_t;

typedef struct
{
    uint8_t led_sta[LED_NUM];
    led_ops_t ops;
} led_dev_t;

int led_dev_init(led_ops_t *ops);
void led_dev_scan(void);

int led_off(uint8_t led_id);
int led_on(uint8_t led_id);

#endif
