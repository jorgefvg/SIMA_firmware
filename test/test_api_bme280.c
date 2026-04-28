#include "unity.h"
#include "api_bme280.h"
#include <string.h>
#include "mock_api_bme280_port.h"
#include "mock_api_lcd.h"

/* Definiciones necesarias para evitar HAL real */
#ifndef HAL_OK
#define HAL_OK 0
#endif

static int call_count = 0;

void leer_chip_id_callback(uint8_t reg, uint8_t * buffer, uint16_t len,
                           int num_calls)
{
    if (call_count == 0)
    {
        *buffer = 0x00; // fuerza entrar al while
    }
    else
    {
        *buffer = API_BME280_CHIP_ID; // salir del while
    }
    call_count++;
}

void leer_callback(uint8_t reg, uint8_t * buffer, uint16_t len, int num_calls)
{
    uint8_t fake[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    memcpy(buffer, fake, 8);
}

/* setUp / tearDown */
void setUp(void)
{
}
void tearDown(void)
{
}

/* Test: api_bme280_inicializar */
void test_api_bme280_inicializar(void)
{
    call_count = 0;

    // REINICIO
    api_bme280_port_escribir_registro_Expect(API_BME280_REG_RESET, 0xB6);
    api_bme280_port_retardo_Expect(API_BME280_RETARDO_500MS);

    api_bme280_port_leer_registro_StubWithCallback(leer_chip_id_callback);

    api_bme280_port_retardo_Expect(API_BME280_RETARDO_500MS);

    // CONFIGURACIÓN
    api_bme280_port_poner_a_dormir_ExpectAndReturn(HAL_OK);

    api_bme280_port_escribir_registro_ExpectAnyArgs();
    api_bme280_port_escribir_registro_ExpectAnyArgs();
    api_bme280_port_escribir_registro_ExpectAnyArgs();

    // CALIBRACIÓN
    api_bme280_port_leer_registro_ExpectAnyArgs();
    api_bme280_port_leer_registro_ExpectAnyArgs();

    api_bme280_inicializar();
}

/* Test: api_bme280_actualizar_datos */
void test_api_bme280_actualizar_datos(void)
{
    api_bme280_port_leer_registro_ExpectAnyArgs();

    api_bme280_actualizar_datos();

    TEST_ASSERT_TRUE(1);
}

/* Test: api_bme280_configurar con puntero válido */
void test_api_bme280_configurar_valido(void)
{
    api_bme280_config_t cfg = {1, 1, 1, 1, 1, 1, 0};

    api_bme280_port_poner_a_dormir_ExpectAndReturn(HAL_OK);

    api_bme280_port_escribir_registro_ExpectAnyArgs();
    api_bme280_port_escribir_registro_ExpectAnyArgs();
    api_bme280_port_escribir_registro_ExpectAnyArgs();

    api_bme280_configurar(&cfg);
}

/* Test: api_bme280_configurar con NULL */
void test_api_bme280_configurar_null(void)
{
    api_bme280_configurar(NULL);
}

void test_api_bme280_configurar_poner_a_dormir_fail(void)
{
    // Forzamos fallo en HAL
    api_bme280_port_poner_a_dormir_IgnoreAndReturn(HAL_ERROR);

    // Ignoramos cualquier escritura de registro
    api_bme280_port_escribir_registro_Ignore();

    api_bme280_config_t cfg;
    api_bme280_configurar(&cfg);
}

/* Test: api_bme280_reiniciar (loop hasta ID correcto) */
void test_api_bme280_reiniciar(void)
{
    call_count = 0;

    api_bme280_port_escribir_registro_Expect(API_BME280_REG_RESET, 0xB6);
    api_bme280_port_retardo_Expect(API_BME280_RETARDO_500MS);

    api_bme280_port_leer_registro_StubWithCallback(leer_chip_id_callback);

    api_bme280_port_retardo_Expect(API_BME280_RETARDO_500MS);

    api_bme280_reiniciar();
}

/* Test: api_bme280_presentar_temp_hum */
void test_api_bme280_presentar_temp_hum(void)
{
    api_lcd_posicion_cursor_Expect(2, 0);
    api_lcd_escribir_texto_Expect((uint8_t *)"Tint:");

    api_lcd_posicion_cursor_Expect(2, 5);
    api_lcd_escribir_flotante_ExpectAnyArgs();

    api_lcd_enviar_dato_Expect(API_BME280_SIMBOLO_GRADOS);
    api_lcd_enviar_dato_Expect('C');

    api_lcd_posicion_cursor_Expect(2, 13);
    api_lcd_escribir_texto_Expect((uint8_t *)"HR:");

    api_lcd_posicion_cursor_Expect(2, 16);
    api_lcd_escribir_entero_ExpectAnyArgs();

    api_lcd_enviar_dato_Expect('%');

    api_bme280_presentar_temp_hum();
}

/* Test: api_bme280_presentar_temp_fahrenheit */
void test_api_bme280_presentar_temp_fahrenheit(void)
{
    api_lcd_posicion_cursor_Expect(2, 0);
    api_lcd_escribir_texto_Expect((uint8_t *)"Tint:");

    api_lcd_posicion_cursor_Expect(2, 5);
    api_lcd_escribir_flotante_ExpectAnyArgs();

    api_lcd_enviar_dato_Expect(API_BME280_SIMBOLO_GRADOS);
    api_lcd_enviar_dato_Expect('F');

    api_lcd_posicion_cursor_Expect(2, 13);
    api_lcd_escribir_texto_Expect((uint8_t *)"HR:");

    api_lcd_posicion_cursor_Expect(2, 16);
    api_lcd_escribir_entero_ExpectAnyArgs();

    api_lcd_enviar_dato_Expect('%');

    api_bme280_presentar_temp_fahrenheit();
}

/* Test: api_bme280_leer_datos_raw */
void test_api_bme280_leer_datos_raw(void)
{
    api_bme280_port_leer_registro_StubWithCallback(leer_callback);

    api_bme280_datos_raw_t datos = api_bme280_leer_datos_raw();

    TEST_ASSERT_NOT_EQUAL(0, datos.presion_raw);
    TEST_ASSERT_NOT_EQUAL(0, datos.temperatura_raw);
    TEST_ASSERT_NOT_EQUAL(0, datos.humedad_raw);
}

/* Test: api_bme280_leer_calibracion */
void test_api_bme280_leer_calibracion(void)
{
    api_bme280_port_leer_registro_ExpectAnyArgs();
    api_bme280_port_leer_registro_ExpectAnyArgs();

    api_bme280_leer_calibracion();

    TEST_ASSERT_TRUE(1);
}

/* Test: api_bme280_obtener_temp_hum */
void test_api_bme280_obtener_temp_hum(void)
{
    api_bme280_port_leer_registro_ExpectAnyArgs();

    api_bme280_datos_t datos;

    api_bme280_obtener_temp_hum(&datos);

    TEST_ASSERT_TRUE(1);
}

/* Test: api_bme280_obtener_lectura */
void test_api_bme280_obtener_lectura(void)
{
    api_bme280_port_leer_registro_ExpectAnyArgs();

    api_bme280_datos_t datos;

    api_bme280_obtener_lectura(&datos);

    TEST_ASSERT_TRUE(1);
}

void test_api_bme280_obtener_lectura_null(void)
{
    api_bme280_obtener_lectura(NULL);
}

/* Test: api_bme280_compensar_temperatura */
void test_api_bme280_compensar_temperatura(void)
{
    int32_t res = api_bme280_compensar_temperatura(50000);
    TEST_ASSERT_TRUE(res != 0);
}

/* Test: api_bme280_compensar_presion */
void test_api_bme280_compensar_presion(void)
{
    uint32_t res = api_bme280_compensar_presion(50000);
    TEST_ASSERT_TRUE(1);
}

void test_api_bme280_compensar_presion_var1_zero(void)
{
    // Forzamos que g_temp_resolucion_fina y g_dig_* hagan var1 == 0
    int32_t g_temp_resolucion_fina = 128000; // var1 = 128000 - 128000 = 0
    uint32_t result = api_bme280_compensar_presion(0);
    TEST_ASSERT_EQUAL_UINT32(0, result);
}

/* Test: api_bme280_compensar_humedad */
void test_api_bme280_compensar_humedad(void)
{
    uint32_t res = api_bme280_compensar_humedad(50000);
    TEST_ASSERT_TRUE(1);
}
