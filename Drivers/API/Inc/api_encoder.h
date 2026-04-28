/** @file api_encoder.h
 *  @brief Prototipos de funciones para utilizar un encoder rotatorio KY-040.
 *
 *  @note API para el manejo del encoder rotatorio de alto nivel.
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

/* --- Definir para evitar la inclusión recursiva ----------------------------*/
#ifndef API_INC_API_ENCODER_H_
#define API_INC_API_ENCODER_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdio.h>
#include <stdbool.h>
#include "api_delay.h"

    /* --- Definición y macros
     * ---------------------------------------------------*/

#define API_ENCODER_DEMORA_BASE_MS 40

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    // Sentidos de giro posibles del encoder
    typedef enum
    {
        NOGIRA,
        IZQ,
        DER

    } api_encoder_giro_t;

    typedef enum
    {
        INI,
        E00,
        E11,
        E01Der,
        E10Der,
        E01Izq,
        E10Izq,

    } api_encoder_estado_mef_t;

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Inicializa el hardware y la MEF del encoder
     */
    void api_encoder_inicializar(void);

    /**
     * @brief  Actualiza el estado de la MEF (llamar periódicamente)
     */
    void api_encoder_actualizar_mef(void);

    /**
     * @brief  Funciòn que devuelve el estado del enconder si esta girando y en
     * que sentido
     * @return api_encoder_giro_t el sentido de giro IZQ, DER o NOGIRA
     */
    api_encoder_giro_t api_encoder_leer(void);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_ENCODER_H_ */
