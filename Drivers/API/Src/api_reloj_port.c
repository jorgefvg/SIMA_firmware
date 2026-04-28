/** @file api_reloj_port.c
 *  @brief Implementación de la comunicación entre api_reloj y la HAL de STM.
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

/* --- Inclusiones de archivos externos --------------------------------------*/
#include "api_reloj_port.h"
#include "i2c.h"
#include "stm32l4xx_hal.h"

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_reloj_port_escribir_calendario(api_reloj_t reloj_datos)
{

    if (HAL_I2C_Mem_Write(&hi2c1, API_RELOJ_PORT_DIRECCION,
                          API_RELOJ_PORT_REG_0, I2C_MEMADD_SIZE_8BIT,
                          (uint8_t *)&reloj_datos, sizeof(api_reloj_t),
                          HAL_MAX_DELAY) != HAL_OK)
    {
        Error_Handler();
    }
}

void api_reloj_port_leer_calendario(api_reloj_t * p_reloj)
{
    if (HAL_I2C_Mem_Read(&hi2c1, API_RELOJ_PORT_DIRECCION,
                         API_RELOJ_PORT_REG_SEGUNDOS, I2C_MEMADD_SIZE_8BIT,
                         (uint8_t *)p_reloj, sizeof(api_reloj_t),
                         HAL_MAX_DELAY) != HAL_OK)
    {
        Error_Handler();
    }
}

void api_reloj_port_escribir_byte(uint8_t valor, uint8_t direccion)
{
    if (HAL_I2C_Mem_Write(&hi2c1, API_RELOJ_PORT_DIRECCION, direccion,
                          I2C_MEMADD_SIZE_8BIT, &valor, API_RELOJ_PORT_REG_1,
                          HAL_MAX_DELAY) != HAL_OK)
    {
        Error_Handler();
    }
}

void api_reloj_port_leer_byte(uint8_t * p_valor, uint8_t direccion)
{
    if (HAL_I2C_Mem_Read(&hi2c1, API_RELOJ_PORT_DIRECCION, direccion,
                         I2C_MEMADD_SIZE_8BIT, (uint8_t *)p_valor,
                         API_RELOJ_PORT_REG_1, HAL_MAX_DELAY) != HAL_OK)
    {
        Error_Handler();
    }
}

api_reloj_port_temp_t api_reloj_port_leer_temperatura(void)
{
    api_reloj_port_temp_t temp = {0, 0};
    if (HAL_I2C_Mem_Read(&hi2c1, API_RELOJ_PORT_DIRECCION,
                         API_RELOJ_PORT_REG_TEMPERATURA, I2C_MEMADD_SIZE_8BIT,
                         (uint8_t *)&temp, sizeof(temp),
                         HAL_MAX_DELAY) != HAL_OK)
    {
        Error_Handler();
    }
    return temp;
}

/* --- Cierre de documentación -----------------------------------------------*/
