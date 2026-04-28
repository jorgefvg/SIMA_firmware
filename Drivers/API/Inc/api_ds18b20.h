/** @file api_ds18b20.h
 *  @brief Prototipos de funciones para la gestión del sensor ds18b20.
 *
 * Proporciona funciones para inicializar el sensor y obtener mediciones
 * de temperatura.
 *
 * @note API para el manejo del sensor ds18b20 de alto nivel.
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
#ifndef API_INC_API_DS18B20_H_
#define API_INC_API_DS18B20_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdbool.h>
#include <stdint.h>
#include "main.h"
#include "libs_onewire.h"

/* --- Definición y macros ---------------------------------------------------*/
#define API_DS18B20_ID             0x28
#define API_DS18B20_ERROR          -10000
#define API_DS18B20_SIMBOLO_GRADOS 223

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /**
     * @brief Códigos de comando del ds18b20.
     */
    typedef enum
    {
        DS18B20_CMD_CONV = 0x44,   //!< Iniciar conversión de temperatura
        DS18B20_CMD_CONF = 0x4E,   //!< Escribir en registro de configuración
        DS18B20_CMD_READ = 0xBE,   //!< Leer scratchpad
        DS18B20_CMD_RECALL = 0xB8, //!< Recuperar EEPROM
        DS18B20_CMD_POWER = 0xB4   //!< Verificar modo de alimentación

    } api_ds18b20_cmd_t;

    /**
     * @brief Resolución del ds18b20 (bits de conversión).
     */
    typedef enum
    {
        DS18B20_CNV_BIT_9 = 9,
        DS18B20_CNV_BIT_10 = 10,
        DS18B20_CNV_BIT_11 = 11,
        DS18B20_CNV_BIT_12 = 12

    } api_ds18b20_resolucion_t;

    /**
     * @brief Tiempos de conversión (en ms) según la resolución.
     */
    typedef enum
    {
        DS18B20_CNV_TIM_9 = 100UL,
        DS18B20_CNV_TIM_10 = 200UL,
        DS18B20_CNV_TIM_11 = 400UL,
        DS18B20_CNV_TIM_12 = 800UL

    } api_ds18b20_tiempo_cnv_t;

    /**
     * @brief Estructura de configuración del ds18b20.
     */
    typedef struct
    {
        int8_t alarm_low;  //!< Umbral de alarma de temperatura baja.
        int8_t alarm_high; //!< Umbral de alarma de temperatura alta.
        api_ds18b20_resolucion_t
            cnv_bit; //!< Resolución de temperatura (9–12 bit).

    } api_ds18b20_config_t;

    /**
     * @brief Manejador del driver ds18b20.
     */
    typedef struct
    {
        ow_t one_wire; //!< Manejador de la interfaz One-Wire.
        uint32_t ds18b20_tiempo_inicio;
        api_ds18b20_tiempo_cnv_t tiempo_cnv;
        api_ds18b20_resolucion_t resolucion_ultima;

    } api_ds18b20_t;

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Inicializa el sensor ds18b20
     */
    void api_ds18b20_inicializar(void);

    /**
     * @brief Actualiza la mef del sensor ds18b20
     */
    void api_ds18b20_actualizar_mef(void);

    /**
     * @brief Actualiza la mef version fahrenheit del sensor ds18b20
     */
    void api_ds18b20_actualizar_fahrenheit_mef(void);

    /**
     * @brief Inicializa el manejador ds18b20 con la configuración One-Wire.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @param p_init Puntero a los datos de inicialización.
     */
    void api_ds18b20_iniciar(api_ds18b20_t * p_ds18b20, ow_init_t * p_init);

    /**
     * @brief Verifica si el bus ds18b20 está ocupado.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @return true si está ocupado, false si está inactivo.
     */
    bool api_ds18b20_esta_ocupado(api_ds18b20_t * p_ds18b20);

    /**
     * @brief Obtiene el último error ocurrido en el ds18b20.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @return Último código de error (ow_err_t).
     */
    ow_err_t api_ds18b20_leer_ultimo_error(api_ds18b20_t * p_ds18b20);

    /**
     * @brief Inicia la búsqueda para actualizar los ROM ID en el bus 1-Wire.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @return Último código de error (ow_err_t).
     */
    ow_err_t api_ds18b20_actualizar_rom_id(api_ds18b20_t * p_ds18b20);

    /**
     * @brief Envía el comando de inicio de conversión a todos los dispositivos.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @return Último código de error (ow_err_t).
     */
    ow_err_t api_ds18b20_iniciar_conversion(api_ds18b20_t * p_ds18b20);

    /**
     * @brief Establece una nueva configuración en el sensor.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @param p_config Puntero a la nueva configuración.
     * @return Último código de error (ow_err_t).
     */
    ow_err_t api_ds18b20_escribir_config(api_ds18b20_t * p_ds18b20,
                                         api_ds18b20_config_t * p_config);

    /**
     * @brief Verifica si la conversión de temperatura ha finalizado.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @return true si está listo, de lo contrario false.
     */
    bool api_ds18b20_esta_conversion_lista(api_ds18b20_t * p_ds18b20);

#if (OW_MAX_DEVICE == 1)
    /**
     * @brief Envía una solicitud de lectura de temperatura (dispositivo único).
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @return Último código de error (ow_err_t).
     */
    ow_err_t api_ds18b20_solicitar_lectura(api_ds18b20_t * p_ds18b20);
#else
/**
 * @brief Envía una solicitud de lectura de temperatura para un ID específico.
 * @param p_ds18b20 Puntero a la estructura de gestión.
 * @param rom_id Índice del ROM ID seleccionado.
 * @return Último código de error (ow_err_t).
 */
ow_err_t api_ds18b20_solicitar_lectura(api_ds18b20_t * p_ds18b20,
                                       uint8_t rom_id);
#endif

    /**
     * @brief Lee la temperatura desde el buffer en grados Celsius.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @return Temperatura en Celsius * 100 (ej. 1025 = 10.25°C), o
     * DS18B20_ERROR si falla.
     */
    int16_t api_ds18b20_leer_temp_celsius(api_ds18b20_t * p_ds18b20);

    /**
     * @brief Convierte una temperatura de Celsius a Fahrenheit.
     * @param temp_c Temperatura en Celsius * 100.
     * @return Temperatura en Fahrenheit * 100, o DS18B20_ERROR si falla.
     */
    int16_t api_ds18b20_leer_temp_fahrenheit(int16_t temp_c);

    /**
     * @brief Lee la resolución de la última conversión.
     * @param p_ds18b20 Puntero a la estructura de gestión.
     * @return Valor de tipo ds18b20_resolucion_t.
     */
    api_ds18b20_resolucion_t
    api_ds18b20_ult_resolucion(api_ds18b20_t * p_ds18b20);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_DS18B20_H_ */
