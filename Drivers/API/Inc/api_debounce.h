/** @file api_debounce.h
 *  @brief Prototipos de funciones para la gestión del antirebote(debounce).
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
#ifndef API_INC_API_DEBOUNCE_H_
#define API_INC_API_DEBOUNCE_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

    /* --- Definición y macros
     * ---------------------------------------------------*/

#define API_DEBOUNCE_TIEMPO_LARGO_MS 3000
#define API_DEBOUNCE_TIEMPO_BASE_MS  40

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /**
     * @brief Estados lógicos del botón para el usuario
     */
    typedef enum
    {
        SUELTO,
        PRESIONADO,
        PRES_LARGO_TIEMPO,
    } api_debounce_estado_boton_t;

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief  Inicializa la MEF y los retardos del antirebote
     */
    void api_debounce_inicializar_mef(void);

    /**
     * @brief  Actualiza la lógica de la MEF (debe llamarse periódicamente)
     */
    void api_debounce_actualizar_mef(void);

    /**
     * @brief  Lee el estado actual detectado del pulsador y lo resetea
     */
    api_debounce_estado_boton_t api_debounce_leer_boton(void);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_DEBOUNCE_H_ */
