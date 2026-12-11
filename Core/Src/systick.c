
#include <stdint.h>
#include "stm32f446xx.h"
#include "systick.h"

volatile uint32_t system_ms = 0;

void SysTick_Init(void)
{
    /*
     * Assuming the processor clock (HCLK) is 84 MHz.
     * We want one interrupt every 1 millisecond.
     *
     * Reload value = (Clock frequency / 1000) - 1
     *              = (84000000 / 1000) - 1
     *              = 83999
     */

    SysTick->LOAD = 83999U;

    // Clear the current counter value
    SysTick->VAL = 0U;

    // Enable SysTick, enable its interrupt,
    // and select processor clock (HCLK).
    SysTick->CTRL = (1U << 2) |
                    (1U << 1) |
                    (1U << 0);
}

