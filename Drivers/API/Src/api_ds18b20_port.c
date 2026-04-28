/** @file api_ds18b20_port.c
 *  @brief Implementación de la comunicación entre api_ds18b20 y la HAL
 * de STM.
 *
 * @note API para el manejo del sensor ds18b20 de bajo nivel.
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
#include "api_ds18b20_port.h"
#include <stdint.h>
#include "stm32l4xx_hal.h"

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

uint32_t api_ds18b20_port_obtener_tiempo(void)
{

    uint32_t ds18b20_tiempo = HAL_GetTick();

    return ds18b20_tiempo;
}

/* --- Cierre de documentación -----------------------------------------------*/
