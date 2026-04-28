/** @file api_encoder_port.h
 *  @brief Prototipos de funciones para la comunicación entre api_encoder y la
 * HAL de STM.
 *
 *  @note API para el manejo del encoder rotatorio de bajo nivel.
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
#ifndef API_INC_API_ENCODER_PORT_H_
#define API_INC_API_ENCODER_PORT_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include "stm32l4xx_hal.h"

    /* --- Definición y macros
     * ---------------------------------------------------*/

#define NOENC   0
#define PINCLK  GPIO_PIN_0
#define PORTCLK GPIOC
#define PINDT   GPIO_PIN_1
#define PORTDT  GPIOC
#define PINSW   GPIO_PIN_2
#define PORTSW  GPIOC

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Inicializa los pines GPIO configurados para el encoder.
     */
    void api_encoder_port_inicializar(void);

    /**
     * @brief Lee el estado combinado de los pines DT y CLK.
     * @return uint8_t Valor con el estado de los pines.
     */
    uint8_t api_encoder_port_leer_pines(void);

    /**
     * @brief Lee el estado del pulsador (Switch) del encoder.
     * @return true si el pulsador está presionado, false en caso contrario.
     */
    bool api_encoder_port_leer_pulsador(void);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_ENCODER_PORT_H_ */
