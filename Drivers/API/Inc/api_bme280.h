/** @file api_bme280.h
 *  @brief Prototipos de funciones para la gestión del sensor BME280.
 *
 * Proporciona funciones para inicializar el sensor y obtener mediciones
 * de temperatura, presión, humedad y altitud.
 *
 * @note API para el manejo del sensor BME280 de alto nivel.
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
#ifndef API_INC_API_BME280_H_
#define API_INC_API_BME280_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdint.h>

/* --- Definición y macros ---------------------------------------------------*/
#define API_BME280_SIMBOLO_GRADOS 223

// Tamaño de la direccion de memoria interna
#define API_BME280_MEMADD_SIZE 1

// Dirección y registro de identificación
#define API_BME280_DIRECCION_I2C (0x76 << 1)
#define API_BME280_CHIP_ID       0x60

// Direcciones de registros
#define API_BME280_REG_HUM_LSB    0xFE
#define API_BME280_REG_HUM_MSB    0xFD

#define API_BME280_REG_TEMP_XLSB  0xFC
#define API_BME280_REG_TEMP_LSB   0xFB
#define API_BME280_REG_TEMP_MSB   0xFA

#define API_BME280_REG_PRESS_XLSB 0xF9
#define API_BME280_REG_PRESS_LSB  0xF8
#define API_BME280_REG_PRESS_MSB  0xF7

// Dirección base de los registros de datos sin procesar
#define API_BM280_REG_DIRRECION_BASE API_BME280_REG_PRESS_MSB

// Establece la velocidad, el filtro y habilita o deshabilita la interfaz SPI de
// 3 cables
#define API_BME280_REG_CONFIG 0xF5

// Controla el sobremuestreo de temperatura y presión y cambia los modos del
// sensor
#define API_BME280_REG_CTRL_MEAS 0xF4

// Direcciones de registros
#define API_BME280_REG_STATUS 0xF3

// Controla el sobremuestreo de los datos de humedad
#define API_BME280_REG_CTRL_HUM 0xF2

// Registro BME280 RESET, para restablecer BME280, se debe escribir 0xB6 en este
// registro
#define API_BME280_REG_RESET 0xE0

// Contiene el número de chip BME280
#define API_BME280_REG_CHIP_ID 0xD0

// Dirección base de los registros de calibración que contienen palabras de
// compensación de 0 a 25
#define API_BME280_CALIB00_ADDR 0x88

// Dirección base de los registros de calibración que contienen las palabras de
// compensación de 26 a 41
#define API_BME280_CALIB26_ADDR 0xE1

// Opciones de configuración

// Oversampling
#define API_BME280_OVERSAMPLING_OFF 0x0
#define API_BME280_OVERSAMPLING_X1  0x1
#define API_BME280_OVERSAMPLING_X2  0x2
#define API_BME280_OVERSAMPLING_X4  0x3
#define API_BME280_OVERSAMPLING_X8  0x4
#define API_BME280_OVERSAMPLING_X16 0x5

// Modos de operación
#define API_BME280_MODO_SLEEP  0x0
#define API_BME280_MODO_FORCED 0x1
#define API_BME280_MODO_NORMAL 0x3

// Tiempo de standby
#define API_BME280_TSB_0_5_MS  0
#define API_BME280_TSB_62_MS   1
#define API_BME280_TSB_125_MS  2
#define API_BME280_TSB_250_MS  3
#define API_BME280_TSB_500_MS  4
#define API_BME280_TSB_1000_MS 5
#define API_BME280_TSB_10_MS   6
#define API_BME280_TSB_20_MS   7

// Filtro interno
#define API_BME280_FILTRO_OFF 0x0
#define API_BME280_FILTRO_X2  0x1
#define API_BME280_FILTRO_X4  0x2
#define API_BME280_FILTRO_X8  0x3
#define API_BME280_FILTRO_X16 0x4

// Interfaz SPI
#define API_BME280_SPI3_ENABLE  0x1
#define API_BME280_SPI3_DISABLE 0x0

// Tiempos de espera (en milisegundos)
#define API_BME280_RETARDO_1000MS 1000
#define API_BME280_RETARDO_500MS  500

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /**
     * @brief Estructura de datos del sensor (sin procesar)
     */
    typedef struct
    {
        int32_t temperatura_raw;
        int32_t presion_raw;
        int32_t humedad_raw;
    } api_bme280_datos_raw_t;

    /**
     * @brief Estructura de resultados finales procesados
     */
    typedef struct
    {
        float temperatura;
        float presion;
        float humedad;
        float altitud_presion;
        float altitud_barometrica_presion;
    } api_bme280_datos_t;

    /**
     * @brief Configuración de inicialización del sensor
     */
    typedef struct
    {
        uint8_t sobremuestreo_temp;
        uint8_t sobremuestreo_pres;
        uint8_t sobremuestreo_hum;
        uint8_t modo;
        uint8_t tiempo_standby;
        uint8_t filtro;
        uint8_t spi_3_hilos;
    } api_bme280_config_t;

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Realiza la inicialización completa del sensor BME280.
     * @note Esta función debe llamarse después de que el bus I2C esté listo.
     */
    void api_bme280_inicializar(void);

    /**
     * @brief Actualiza los datos del sensor bme280
     */
    void api_bme280_actualizar_datos(void);

    /**
     * @brief  Configura los parámetros de muestreo y modo del sensor.
     *
     * @param  p_config Argumento de inicio BME280 para una estructura
     * api_bme280_config_t que contiene el puntero a la información de
     * configuración.
     */
    void api_bme280_configurar(api_bme280_config_t * p_config);

    /**
     * @brief Ejecuta un reinicio por software del dispositivo.
     */
    void api_bme280_reiniciar(void);

    /**
     * @brief Muestra temperatura y humedad del sensor BME280.
     */
    void api_bme280_presentar_temp_hum(void);

    /**
     * @brief Muestra temperatura en fahrenheit y humedad del sensor BME280.
     */
    void api_bme280_presentar_temp_fahrenheit(void);

    /**
     * @brief Obtiene las mediciones finales compensadas.
     * @param p_resultados Puntero donde se almacenarán los datos procesados.
     */
    void api_bme280_obtener_lectura(api_bme280_datos_t * p_resultados);

    /**
     * @brief Obtiene las mediciones finales compensadas de solo temperatura y
     * humedad.
     * @param p_resultados Puntero donde se almacenarán los datos procesados.
     */
    void api_bme280_obtener_temp_hum(api_bme280_datos_t * p_resultados);

    /**
     * @brief Lee los registros de datos actuales sin aplicar compensación.
     * @return Estructura con los valores crudos de Temperatura, Presión y
     * Humedad.
     */
    api_bme280_datos_raw_t api_bme280_leer_datos_raw(void);

    /**
     * @brief Lee y almacena internamente los parámetros de calibración de
     * fábrica.
     */
    void api_bme280_leer_calibracion(void);

    /**
     * @brief  Formula de compensación para la temperatura
     * @param  temperatura_adc dato de temperatura
     */
    int32_t api_bme280_compensar_temperatura(int32_t temperatura_adc);

    /**
     * @brief  Formula de compensación para la presión
     * @param  presion_adc dato de presión
     */
    uint32_t api_bme280_compensar_presion(int32_t presion_adc);

    /**
     * @brief  Formula de compensación para la humedad
     * @param  humedad_adc dato de humedad
     */
    uint32_t api_bme280_compensar_humedad(int32_t humedad_adc);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_BME280_H_ */
