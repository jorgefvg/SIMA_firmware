/** @file api_delay.c
 *  @brief Implementación de un delay no bloqueante.
 *
 * @note API para el manejo de delays no bloqueantes de alto nivel.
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
#include "api_delay.h"
#include "api_delay_port.h"

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_delay_inicializar(api_delay_t * p_delay, api_delay_tick_t duracion)
{
    p_delay->duracion = duracion;
    p_delay->esta_corriendo = false;
}

bool api_delay_leer(api_delay_t * p_delay)
{
    if ((p_delay->esta_corriendo) == false)
    {
        p_delay->esta_corriendo = true;
        p_delay->tiempo_inicio = api_delay_port_obtener_tiempo();
    }
    else
    {
        if (api_delay_port_obtener_tiempo() - p_delay->tiempo_inicio >=
            p_delay->duracion)
        {
            p_delay->esta_corriendo = false;
            return true;
        }
    }
    return false;
}

void api_delay_escribir(api_delay_t * p_delay, api_delay_tick_t duracion)
{
    p_delay->duracion = duracion;
}

/* --- Cierre de documentación -----------------------------------------------*/
