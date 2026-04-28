#ifndef STM32L4XX_HAL_H
#define STM32L4XX_HAL_H

#include <stdint.h>

typedef enum
{
    HAL_OK = 0,
    HAL_ERROR
} HAL_StatusTypeDef;

typedef struct
{
    uint32_t Instance;
} TIM_HandleTypeDef;
typedef struct
{
    uint32_t dummy;
} GPIO_TypeDef;

#define GPIOB      ((GPIO_TypeDef *)0x40020400)
#define GPIO_PIN_0 (1U << 0)
#define GPIO_PIN_1 (1U << 1)
#define GPIO_PIN_2 (1U << 2)

extern TIM_HandleTypeDef htim2;

#define assert_param(expr) ((void)0)

#endif
