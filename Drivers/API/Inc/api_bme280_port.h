/** @file api_bme280_port.h
 *  @brief Prototipos de funciones para la comunicación entre api_bme280 y la
 * HAL de STM.
 *
 *  @note API para el manejo del sensor bme280 de bajo nivel.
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
#ifndef API_INC_API_BME280_PORT_H_
#define API_INC_API_BME280_PORT_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdint.h>
#include "stm32l4xx_hal.h"
#include "api_bme280.h"

    /* --- Definición y macros
     * ---------------------------------------------------*/

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Genera un retardo de tiempo bloqueante.
     * @param delay Tiempo de espera en ms.
     */
    void api_bme280_port_retardo(uint32_t delay);

    /**
     * @brief Escribe un byte en un registro específico del bme280.
     * @param reg_addr Direccción de memoria interna
     * @param valor registro a escribir
     */
    void api_bme280_port_escribir_registro(uint8_t reg_addr, uint8_t valor);

    /**
     * @brief Lee un bytes desde una dirección de registro del bme280.
     * @param reg_addr Dirección de memoria interna
     * @param p_buffer registro a leer
     * @param cantidad cantidad de byte
     */
    void api_bme280_port_leer_registro(uint8_t reg_addr, uint8_t * p_buffer,
                                       uint16_t cantidad);

    /**
     * @brief Cambia el modo del sensor a bajo consumo (Sleep Mode).
     * @return HAL_OK si la operación fue exitosa.
     */
    HAL_StatusTypeDef api_bme280_port_poner_a_dormir(void);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_BME280_PORT_H_ */
