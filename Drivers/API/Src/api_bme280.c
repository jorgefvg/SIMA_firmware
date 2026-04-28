/** @file api_bme280.c
 *  @brief Implementacion del sensor BME280.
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

/* --- Inclusiones de archivos externos --------------------------------------*/
#include "api_bme280.h"
#include "api_bme280_port.h"
#include "api_lcd.h"
#include <math.h>

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/
// Variables de compensación de fábrica
static uint16_t g_dig_t1, g_dig_p1, g_dig_h1, g_dig_h3;
static int16_t g_dig_t2, g_dig_t3, g_dig_p2, g_dig_p3, g_dig_p4, g_dig_p5;
static int16_t g_dig_p6, g_dig_p7, g_dig_p8, g_dig_p9, g_dig_h2, g_dig_h4;
static int16_t g_dig_h5, g_dig_h6;

static int32_t g_temp_resolucion_fina;

/* --- Definición de variables internas --------------------------------------*/
// Definición de la estructura de datos BME280 que almacena parámetros de
// temperatura, presión, humedad y altitud.
api_bme280_datos_t g_bme280;
/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_bme280_inicializar(void)
{

    // Sección de definición de la estructura de inicio
    api_bme280_config_t bme280_iniciar_estructura = {0};

    // Sección de reinicio
    api_bme280_reiniciar();

    // Inicialización del BME280
    bme280_iniciar_estructura.filtro = API_BME280_FILTRO_X8;
    bme280_iniciar_estructura.modo = API_BME280_MODO_NORMAL;
    bme280_iniciar_estructura.sobremuestreo_hum = API_BME280_OVERSAMPLING_X16;
    bme280_iniciar_estructura.sobremuestreo_pres = API_BME280_OVERSAMPLING_X16;
    bme280_iniciar_estructura.sobremuestreo_temp = API_BME280_OVERSAMPLING_X16;
    bme280_iniciar_estructura.spi_3_hilos = API_BME280_SPI3_DISABLE;
    bme280_iniciar_estructura.tiempo_standby = API_BME280_TSB_250_MS;

    api_bme280_configurar(&bme280_iniciar_estructura);

    // Leer coeficientes de calibración una sola vez
    api_bme280_leer_calibracion();
}

void api_bme280_actualizar_datos(void)
{
    /* Lee datos del sensor */
    api_bme280_obtener_temp_hum(&g_bme280);
}

void api_bme280_configurar(api_bme280_config_t * p_config)
{

    uint8_t init = 0u;

    if (p_config != NULL)
    {
        // Poniéndolo en modo de suspensión porque el registro de configuración
        // solo se puede cambiar mientras el BME280 está en modo de suspensión
        if (api_bme280_port_poner_a_dormir() == HAL_OK)
        {

            // Configuración del registro de configuración que controla el
            // tiempo de espera, el filtro y la interfaz SPI de 3 cables
            init = (uint8_t)((p_config->tiempo_standby << 5) |
                             (p_config->filtro << 2) | (p_config->spi_3_hilos));

            api_bme280_port_escribir_registro(API_BME280_REG_CONFIG, init);
        }

        // Configuración del registro API_BME280_REG_CTRL_HUM que controla el
        // sobremuestreo de la humedad
        init = (uint8_t)(p_config->sobremuestreo_hum & 0x07u);

        api_bme280_port_escribir_registro(API_BME280_REG_CTRL_HUM, init);

        // Configuración del registro API_BME280_REG_CTRL_MEAS, que controla el
        // sobremuestreo de la temperatura, la presión y el modo del
        // dispositivo.
        init = (uint8_t)((p_config->sobremuestreo_temp << 5) |
                         (p_config->sobremuestreo_pres << 2) | p_config->modo);

        api_bme280_port_escribir_registro(API_BME280_REG_CTRL_MEAS, init);
    }
}

void api_bme280_reiniciar(void)
{

    uint8_t comando_reset = 0xB6u;
    uint8_t id_leido = 0u;

    api_bme280_port_escribir_registro(API_BME280_REG_RESET, comando_reset);

    api_bme280_port_retardo(API_BME280_RETARDO_500MS);

    // Comprobando si el proceso de restablecimiento se realizó
    api_bme280_port_leer_registro(API_BME280_REG_CHIP_ID, &id_leido,
                                  (uint16_t)sizeof(id_leido));

    // Si el valor del registro de identificación no es igual al ID del chip
    // BME280, que es 0x60, espere hasta que sean iguales entre sí.
    while (id_leido != API_BME280_CHIP_ID)
    {
        api_bme280_port_leer_registro(API_BME280_REG_CHIP_ID, &id_leido,
                                      (uint16_t)sizeof(id_leido));
        api_bme280_port_retardo(API_BME280_RETARDO_500MS);
    }
}

void api_bme280_presentar_temp_hum(void)
{
    api_lcd_posicion_cursor(2, 0);
    api_lcd_escribir_texto((uint8_t *)"Tint:");
    api_lcd_posicion_cursor(2, 5);
    api_lcd_escribir_flotante(g_bme280.temperatura);
    api_lcd_enviar_dato(API_BME280_SIMBOLO_GRADOS);
    api_lcd_enviar_dato('C');
    api_lcd_posicion_cursor(2, 13);
    api_lcd_escribir_texto((uint8_t *)"HR:");
    api_lcd_posicion_cursor(2, 16);
    api_lcd_escribir_entero(g_bme280.humedad);
    api_lcd_enviar_dato('%');
}

void api_bme280_presentar_temp_fahrenheit(void)
{
    api_lcd_posicion_cursor(2, 0);
    api_lcd_escribir_texto((uint8_t *)"Tint:");
    api_lcd_posicion_cursor(2, 5);
    float temp_c = g_bme280.temperatura;
    float temp_f = (temp_c * 9.0f / 5.0f) + 32.0f;
    api_lcd_escribir_flotante(temp_f);
    api_lcd_enviar_dato(API_BME280_SIMBOLO_GRADOS);
    api_lcd_enviar_dato('F');
    api_lcd_posicion_cursor(2, 13);
    api_lcd_escribir_texto((uint8_t *)"HR:");
    api_lcd_posicion_cursor(2, 16);
    api_lcd_escribir_entero(g_bme280.humedad);
    api_lcd_enviar_dato('%');
}

void api_bme280_obtener_lectura(api_bme280_datos_t * p_resultados)
{
    if (p_resultados != NULL)
    {
        api_bme280_datos_raw_t datos_raw = api_bme280_leer_datos_raw();

        p_resultados->temperatura =
            (api_bme280_compensar_temperatura(datos_raw.temperatura_raw)) /
            100.0; // grados
        p_resultados->presion =
            (api_bme280_compensar_presion(datos_raw.presion_raw)) /
            25600.0; // hPa
        p_resultados->humedad =
            (api_bme280_compensar_humedad(datos_raw.humedad_raw)) / 1024.0; //%

        // Cálculo del parámetro de altitud en metros con fórmula simplificada
        // de presión atmosférica
        p_resultados->altitud_presion =
            44330 * (1 - pow(p_resultados->presion / 1013.25, 1 / 5.255));

        // Cálculo del parámetro de altitud en metros con la fórmula de presión
        // barométrica logarítmica
        p_resultados->altitud_barometrica_presion =
            ((log(p_resultados->presion / 1013.25) * (288.16) * (-8.314)) /
             (28.97 * 9.81)) *
            1000;
    }
}

void api_bme280_obtener_temp_hum(api_bme280_datos_t * p_resultados)
{
    api_bme280_datos_raw_t datos_raw;

    datos_raw = api_bme280_leer_datos_raw();

    p_resultados->temperatura =
        api_bme280_compensar_temperatura(datos_raw.temperatura_raw) / 100.0;

    p_resultados->humedad =
        api_bme280_compensar_humedad(datos_raw.humedad_raw) / 1024.0;
}

api_bme280_datos_raw_t api_bme280_leer_datos_raw(void)
{

    uint8_t datos_raw[8];
    api_bme280_datos_raw_t datos_sin_procesar;

    api_bme280_port_leer_registro(API_BM280_REG_DIRRECION_BASE, datos_raw,
                                  (uint16_t)sizeof(datos_raw));

    // Separación del buffer de datos brutos para temperatura, humedad y presión
    datos_sin_procesar.presion_raw =
        (datos_raw[0] << 12) | (datos_raw[1] << 4) | (datos_raw[2] >> 4);
    datos_sin_procesar.temperatura_raw =
        (datos_raw[3] << 12) | (datos_raw[4] << 4) | (datos_raw[5] >> 4);
    datos_sin_procesar.humedad_raw = (datos_raw[6] << 8) | (datos_raw[7]);

    return datos_sin_procesar;
}

void api_bme280_leer_calibracion(void)
{
    uint8_t calib_1[26];
    uint8_t calib_2[7];

    api_bme280_port_leer_registro(API_BME280_CALIB00_ADDR, calib_1,
                                  (uint16_t)sizeof(calib_1));

    api_bme280_port_leer_registro(API_BME280_CALIB26_ADDR, calib_2,
                                  (uint16_t)sizeof(calib_2));

    // Barr-C 1.6: Combinación de bytes con casteo explícito para evitar
    // desbordamiento
    g_dig_t1 = (uint16_t)((calib_1[1] << 8) | calib_1[0]);
    g_dig_t2 = (int16_t)((calib_1[3] << 8) | calib_1[2]);
    g_dig_t3 = (int16_t)((calib_1[5] << 8) | calib_1[4]);

    g_dig_p1 = (uint16_t)((calib_1[7] << 8) | calib_1[6]);
    g_dig_p2 = (int16_t)((calib_1[9] << 8) | calib_1[8]);
    g_dig_p3 = (int16_t)((calib_1[11] << 8) | calib_1[10]);
    g_dig_p4 = (int16_t)((calib_1[13] << 8) | calib_1[12]);
    g_dig_p5 = (int16_t)((calib_1[15] << 8) | calib_1[14]);
    g_dig_p6 = (int16_t)((calib_1[17] << 8) | calib_1[16]);
    g_dig_p7 = (int16_t)((calib_1[19] << 8) | calib_1[18]);
    g_dig_p8 = (int16_t)((calib_1[21] << 8) | calib_1[20]);
    g_dig_p9 = (int16_t)((calib_1[23] << 8) | calib_1[22]);

    g_dig_h1 = calib_1[25];
    g_dig_h2 = (int16_t)((calib_2[1] << 8) | calib_2[0]);
    g_dig_h3 = calib_2[2];
    g_dig_h4 = (int16_t)((calib_2[3] << 4) | (calib_2[4] & 0x0Fu));
    g_dig_h5 = (int16_t)((calib_2[5] << 4) | (calib_2[4] >> 4));
    g_dig_h6 = (int16_t)calib_2[6];
}

int32_t api_bme280_compensar_temperatura(int32_t temperatura_adc)
{
    int32_t var1, var2, temperatura_compensada;

    var1 = ((((temperatura_adc >> 3) - ((int32_t)g_dig_t1 << 1))) *
            ((int32_t)g_dig_t2)) >>
           11;
    var2 = (((((temperatura_adc >> 4) - ((int32_t)g_dig_t1)) *
              ((temperatura_adc >> 4) - ((int32_t)g_dig_t1))) >>
             12) *
            ((int32_t)g_dig_t3)) >>
           14;
    g_temp_resolucion_fina = var1 + var2;
    temperatura_compensada = (g_temp_resolucion_fina * 5 + 128) >> 8;
    return temperatura_compensada;
}

uint32_t api_bme280_compensar_presion(int32_t presion_adc)
{
    int64_t var1, var2, presion_compensada;

    var1 = ((int64_t)g_temp_resolucion_fina) - 128000;
    var2 = var1 * var1 * (int64_t)g_dig_p6;
    var2 = var2 + ((var1 * (int64_t)g_dig_p5) << 17);
    var2 = var2 + (((int64_t)g_dig_p4) << 35);
    var1 = ((var1 * var1 * (int64_t)g_dig_p3) >> 8) +
           ((var1 * (int64_t)g_dig_p2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)g_dig_p1) >> 33;
    if (var1 == 0)
    {
        return 0;
    }
    presion_compensada = 1048576 - presion_adc;
    presion_compensada = (((presion_compensada << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)g_dig_p9) * (presion_compensada >> 13) *
            (presion_compensada >> 13)) >>
           25;
    var2 = (((int64_t)g_dig_p8) * presion_compensada) >> 19;
    presion_compensada =
        ((presion_compensada + var1 + var2) >> 8) + (((int64_t)g_dig_p7) << 4);
    return (uint32_t)(presion_compensada);
}

uint32_t api_bme280_compensar_humedad(int32_t humedad_adc)
{
    int32_t hum_compensada;

    hum_compensada = (g_temp_resolucion_fina - ((int32_t)76800));
    hum_compensada = (((((humedad_adc << 14) - (((int32_t)g_dig_h4) << 20) -
                         (((int32_t)g_dig_h5) * hum_compensada)) +
                        ((int32_t)16384)) >>
                       15) *
                      (((((((hum_compensada * ((int32_t)g_dig_h6)) >> 10) *
                           (((hum_compensada * ((int32_t)g_dig_h3)) >> 11) +
                            ((int32_t)32768))) >>
                          10) +
                         ((int32_t)2097152)) *
                            ((int32_t)g_dig_h2) +
                        8192) >>
                       14));
    hum_compensada =
        (hum_compensada -
         (((((hum_compensada >> 15) * (hum_compensada >> 15)) >> 7) *
           ((int32_t)g_dig_h1)) >>
          4));
    hum_compensada = (hum_compensada < 0 ? 0 : hum_compensada);
    hum_compensada = (hum_compensada > 419430400 ? 419430400 : hum_compensada);
    return (uint32_t)(hum_compensada >> 12);
}

/* --- Cierre de documentación -----------------------------------------------*/
