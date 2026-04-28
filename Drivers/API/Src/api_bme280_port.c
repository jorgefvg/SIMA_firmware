/** @file api_bme280_port.c
 *  @brief Implementación de la comunicación entre api_bme280 y la HAL de STM.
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

/* --- Inclusiones de archivos externos --------------------------------------*/
#include "api_bme280_port.h"
#include "api_bme280.h"
#include "i2c.h"
#include "main.h"

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_bme280_port_retardo(uint32_t delay)
{
    HAL_Delay(delay);
}

void api_bme280_port_escribir_registro(uint8_t reg_addr, uint8_t valor)
{
    if (HAL_I2C_Mem_Write(&hi2c1, (uint16_t)API_BME280_DIRECCION_I2C,
                          (uint16_t)reg_addr, API_BME280_MEMADD_SIZE, &valor,
                          sizeof(valor), HAL_MAX_DELAY) != HAL_OK)
    {
        Error_Handler();
    }
}

void api_bme280_port_leer_registro(uint8_t reg_addr, uint8_t * p_buffer,
                                   uint16_t cantidad)
{
    if (p_buffer != NULL)
    {
        if (HAL_I2C_Mem_Read(&hi2c1, (uint16_t)API_BME280_DIRECCION_I2C,
                             (uint16_t)reg_addr, API_BME280_MEMADD_SIZE,
                             p_buffer, cantidad, HAL_MAX_DELAY) != HAL_OK)
        {
            Error_Handler();
        }
    }
}

HAL_StatusTypeDef api_bme280_port_poner_a_dormir(void)
{
    uint8_t modo_dormir = 0;
    modo_dormir = API_BME280_MODO_SLEEP;

    return HAL_I2C_Mem_Write(&hi2c1, API_BME280_DIRECCION_I2C,
                             API_BME280_REG_CTRL_MEAS, API_BME280_MEMADD_SIZE,
                             &modo_dormir, sizeof(modo_dormir),
                             API_BME280_RETARDO_1000MS);
}

/* --- Cierre de documentación -----------------------------------------------*/
