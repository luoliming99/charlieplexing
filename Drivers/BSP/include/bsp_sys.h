#ifndef __BSP_SYS_H
#define __BSP_SYS_H

#include "stm32l4xx.h"
#include "core_cm4.h"
#include "stm32l4xx_hal.h"


/*函数声明*******************************************************************************************/

void Error_Handler(void);

void sys_nvic_set_vector_table(uint32_t baseaddr, uint32_t offset);                         /* 设置中断偏移量 */
void sys_standby(void);                                                                     /* 进入待机模式 */
void sys_soft_reset(void);                                                                  /* 系统软复位 */
void SystemClock_Config(void);                                                              /* 配置系统时钟 */

void delay_init(uint16_t sysclk);
void delay_us(uint32_t nus);
void delay_ms(uint16_t nms);


/* 以下为汇编函数 */
void sys_wfi_set(void);             /* 执行WFI指令 */
void sys_intx_disable(void);        /* 关闭所有中断 */
void sys_intx_enable(void);         /* 开启所有中断 */
void sys_msr_msp(uint32_t addr);    /* 设置栈顶地址 */

#endif

