/** @file api_encoder_port.c
 *  @brief Implementación de la comunicación entre api_encoder y la HAL de
 * STM32.
 *
 *  @note API para el manejo del encoder rotatorio de bajo nivel.
 *
 * | REV | YYYY.MM.DD | Autor           | Descripción de los cambios           |
 * |-----|------------|-----------------|--------------------------------------|
 * |   1 | 2025.12.2  | Jorge Vásquez   | Versión inicial del archivo          |
 *
 *  @par Copyright:
 *  (c) 2025 Jorge Vásquez <jorgefernandov10@gmail.com>
 *  TODOS LOS DERECHOS RESERVADOS. No use, modifique o publique este archivo sin
 *  la autorización expresa del autor.
 */

/* --- Inclusiones de archivos externos --------------------------------------*/
#include "api_encoder_port.h"

/* --- Definición y macros ---------------------------------------------------*/
#define DESPLAZAMIENTO_BIT_DT 1

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_encoder_port_inicializar(void)
{

    GPIO_InitTypeDef gpio_inicializar_estructura;

    /* Habilitar el reloj del puerto GPIOD */
    __HAL_RCC_GPIOC_CLK_ENABLE();

    /* Configurar pines CLK y DT como entrada con Pull-up */
    gpio_inicializar_estructura.Pin = PINCLK | PINDT;
    gpio_inicializar_estructura.Mode = GPIO_MODE_INPUT;
    gpio_inicializar_estructura.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(PORTCLK, &gpio_inicializar_estructura);

    gpio_inicializar_estructura.Pin = PINSW;
    gpio_inicializar_estructura.Mode = GPIO_MODE_INPUT;
    gpio_inicializar_estructura.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(PORTSW, &gpio_inicializar_estructura);
}

uint8_t api_encoder_port_leer_pines(void)
{
    uint8_t estado = 0;
    estado = HAL_GPIO_ReadPin(PORTCLK, PINCLK);
    estado += (HAL_GPIO_ReadPin(PORTDT, PINDT) << DESPLAZAMIENTO_BIT_DT);
    return estado;
}

bool api_encoder_port_leer_pulsador(void)
{

    return !HAL_GPIO_ReadPin(PORTSW, PINSW);
}

/* --- Cierre de documentación -----------------------------------------------*/
