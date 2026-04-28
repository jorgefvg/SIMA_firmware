/** @file api_delay_port.h
 *  @brief Prototipos de funciones para la comunicación entre api_delay y la HAL
 * de STM.
 *
 *  Este archivo declara las funciones utilizadas en api_delay_port.c, las
 * cuales permiten interactuar con la HAL de STM32 para obtener una marca de
 * tiempo en milisegundos.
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

/* --- Definir para evitar la inclusión recursiva ----------------------------*/
#ifndef API_INC_API_DELAY_PORT_H_
#define API_INC_API_DELAY_PORT_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdint.h>
#include "api_delay.h"

    /* --- Definición y macros
     * ---------------------------------------------------*/

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Obtiene la cuenta actual de tiempo del sistema en milisegundos.
     *
     * Esta función actúa como capa de abstracción sobre HAL_GetTick().
     * @return api_delay_tick_t Valor actual de los ticks del sistema.
     */
    api_delay_tick_t api_delay_port_obtener_tiempo(void);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_DELAY_PORT_H_ */
