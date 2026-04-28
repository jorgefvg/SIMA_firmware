/** @file api_lcd_port.c
 *  @brief Implementación de la comunicación entre api_lcd y la HAL de STM.
 *
 *  @note API para el manejo del LCD de bajo nivel.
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
#include "api_lcd_port.h"
#include "stm32l4xx_hal.h"
#include "api_lcd.h"
#include "i2c.h"
#include "main.h"

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_lcd_port_retardo(uint32_t delay)
{
    HAL_Delay(delay);
}

void api_lcd_port_escribir_byte(uint8_t valor)
{
    if (HAL_I2C_Master_Transmit(&hi2c1, LCD_DIRECCION, &valor, sizeof(valor),
                                HAL_MAX_DELAY) != HAL_OK)
    {
        Error_Handler();
    }
}

/* --- Cierre de documentación -----------------------------------------------*/
