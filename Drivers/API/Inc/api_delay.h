/** @file api_delay.h
 *  @brief Prototipos de funciones para la gestión de delays no bloqueantes.
 *
 *  Se declaran las funciones utilizadas en api_delay.c, las cuales permiten
 * implementar retardos sin bloquear la ejecución del programa principal.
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

/* --- Definir para evitar la inclusión recursiva ----------------------------*/
#ifndef API_INC_API_DELAY_H_
#define API_INC_API_DELAY_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

    /* --- Definición y macros
     * ---------------------------------------------------*/

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /**
     * @brief Alias para el conteo de tiempo en milisegundos.
     */
    typedef uint32_t api_delay_tick_t;

    /**
     * @brief Estructura para gestionar retardos no bloqueantes.
     */
    typedef struct
    {
        api_delay_tick_t tiempo_inicio; //!< Marca de tiempo inicial.
        api_delay_tick_t duracion;      //!< Tiempo total del retardo.
        bool esta_corriendo;            //!< Estado de actividad del retardo.
    } api_delay_t;

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Inicializa la estructura del retardo.
     * @param p_delay Puntero a la estructura de gestión.
     * @param duracion Tiempo de espera deseado en ms.
     */
    void api_delay_inicializar(api_delay_t * p_delay,
                               api_delay_tick_t duracion);

    /**
     * @brief Verifica si el tiempo del retardo se ha cumplido.
     * @param p_delay Puntero a la estructura de gestión.
     * @return true si el tiempo expiró, false si sigue contando o se reinició.
     */
    bool api_delay_leer(api_delay_t * p_delay);

    /**
     * @brief Actualiza la duración de un retardo existente.
     * @param p_delay Puntero a la estructura de gestión.
     * @param duracion Nueva duración en ms.
     */
    void api_delay_escribir(api_delay_t * p_delay, api_delay_tick_t duracion);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_DELAY_H_ */
