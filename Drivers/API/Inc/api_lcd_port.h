/** @file api_lcd_port.h
 *  @brief Prototipos de funciones para la comunicación de api_lcd y la HAL de
 * STM.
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

/* --- Definir para evitar la inclusión recursiva ----------------------------*/

#ifndef API_INC_API_LCD_PORT_H_
#define API_INC_API_LCD_PORT_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdio.h>
#include <stdint.h>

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
    void api_lcd_port_retardo(uint32_t delay);

    /**
     * @brief Envía un byte de datos al bus de comunicación i2c.
     * @param valor Dato de 8 bits a transmitir al expansor de E/S.
     */
    void api_lcd_port_escribir_byte(uint8_t valor);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_LCD_PORT_H_ */
