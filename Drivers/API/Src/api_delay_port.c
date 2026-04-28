/** @file api_delay_port.c
 *  @brief Implementación de la comunicación entre api_delay y la HAL de STM32.
 *
 * @note API para el manejo de delays no bloqueantes de bajo nivel.
 *
 * | REV | YYYY.MM.DD | Autor           | Descripción de los cambios           |
 * |-----|------------|-----------------|--------------------------------------|
 * |   1 | 2025.11.14 | Jorge Vásquez   | Versión inicial del archivo          |
 *
 *  @par Copyright:
 *  (c) 2025 Jorge Vásquez <jorgefernandov10@gmail.com>
 *  TODOS LOS DERECHOS RESERVADOS. No use, modifique o publique este archivo sin
 *  la autorización expresa del autor.
 */

/* --- Inclusiones de archivos externos --------------------------------------*/
#include "api_delay_port.h"
#include "stm32l4xx_hal.h"

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

api_delay_tick_t api_delay_port_obtener_tiempo(void)
{

    api_delay_tick_t tiempo = HAL_GetTick();

    return tiempo;
}

/* --- Cierre de documentación -----------------------------------------------*/
