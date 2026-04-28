/** @file api_reloj_port.h
 *  @brief Prototipos de funciones para la comunicación entre api_reloj y la HAL
 * de STM.
 *
 * @note API para el manejo del reloj de bajo nivel.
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
#ifndef API_INC_API_RELOJ_PORT_H_
#define API_INC_API_RELOJ_PORT_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdio.h>
#include "stm32l4xx_hal.h"
#include <stdbool.h>
#include "api_reloj.h"

/* --- Definición y macros ---------------------------------------------------*/
#define API_RELOJ_PORT_DIRECCION       (0x68 << 1)
#define API_RELOJ_PORT_REG_SEGUNDOS    0x00
#define API_RELOJ_PORT_REG_TEMPERATURA 0x11
#define API_RELOJ_PORT_REG_0           0
#define API_RELOJ_PORT_REG_1           1

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/
    /**
     * @brief Estructura para almacenar la temperatura descompuesta del RTC.
     */
    typedef struct
    {
        uint8_t temp_ent;
        uint8_t temp_dec;

    } api_reloj_port_temp_t;

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Escribe la configuración completa del calendario en el hardware
     * RTC.
     * @param reloj_datos Constante a los datos a escribir.
     */
    void api_reloj_port_escribir_calendario(api_reloj_t reloj_datos);

    /**
     * @brief Lee el calendario actual desde el hardware RTC.
     * @param p_reloj Puntero a la estructura donde se guardará la lectura.
     */
    void api_reloj_port_leer_calendario(api_reloj_t * p_reloj);

    /**
     * @brief Escribe un byte individual en un registro específico del RTC.
     * @param valor Dato a escribir.
     * @param direccion Dirección del registro destino.
     */
    void api_reloj_port_escribir_byte(uint8_t valor, uint8_t direccion);

    /**
     * @brief Lee un byte individual desde un registro específico del RTC.
     * @param p_valor Puntero donde se almacenará el dato leído.
     * @param direccion Dirección del registro a consultar.
     */
    void api_reloj_port_leer_byte(uint8_t * p_valor, uint8_t direccion);

    /**
     * @brief Lee el sensor de temperatura interno del hardware RTC.
     * @return api_reloj_port_temp_t Estructura con la temperatura procesada.
     */
    api_reloj_port_temp_t api_reloj_port_leer_temperatura(void);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_RELOJ_PORT_H_ */
