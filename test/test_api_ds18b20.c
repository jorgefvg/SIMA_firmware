#include "unity.h"
#include "stm32_defines.h"
#include "api_ds18b20.h"
#include "mock_libs_onewire.h"
#include "mock_api_ds18b20_port.h"
#include "mock_api_lcd.h"
#include "mock_api_confort_termico.h"
#include "mock_tim.h"
#include <string.h>

#undef assert_param
#define assert_param(expr) ((void)0)

// Variables
static api_ds18b20_t ds18;
TIM_HandleTypeDef htim2;

api_ds18b20_t g_ds18b20;

uint8_t g_estado_ds18b20;

// Buffer fake para lectura
static uint8_t fake_data[9];

// Callback
static uint16_t ow_read_resp_cb(ow_t * handle, uint8_t * data, uint16_t size,
                                int calls)
{
    if (data && size == 9)
    {
        memcpy(data, fake_data, 9);
        return 9;
    }
    return 0;
}

void setUp(void)
{
    memset(&ds18, 0, sizeof(ds18));
    memset(fake_data, 0, sizeof(fake_data));
}

void tearDown(void)
{
}

// Variable para capturar el callback static
static void (*captured_callback)(TIM_HandleTypeDef *);

// STUBS

void save_callback_stub(ow_t * handle, const ow_init_t * init, int calls)
{
    captured_callback = init->tim_cb;
}

// Tests

void test_api_ds18b20_inicializar_debe_configurar_e_iniciar(void)
{
    ow_init_ExpectAnyArgs();

    ow_update_rom_id_ExpectAndReturn(&g_ds18b20.one_wire, OW_ERR_NONE);

    ow_is_busy_ExpectAndReturn(&g_ds18b20.one_wire, false);

    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);

    ow_is_busy_ExpectAndReturn(&g_ds18b20.one_wire, false);

    api_ds18b20_inicializar();
}

void test_api_ds18b20_inicializar_con_espera_ocupado(void)
{
    ow_init_ExpectAnyArgs();

    ow_update_rom_id_ExpectAndReturn(&g_ds18b20.one_wire, OW_ERR_NONE);

    ow_is_busy_ExpectAndReturn(&g_ds18b20.one_wire, true);
    ow_is_busy_ExpectAndReturn(&g_ds18b20.one_wire, false);

    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);

    ow_is_busy_ExpectAndReturn(&g_ds18b20.one_wire, true);
    ow_is_busy_ExpectAndReturn(&g_ds18b20.one_wire, false);

    api_ds18b20_inicializar();
}

void test_ds18_tim_cb_debe_llamar_a_ow_callback(void)
{

    ow_init_Stub(save_callback_stub);

    ow_update_rom_id_IgnoreAndReturn(OW_ERR_NONE);
    ow_is_busy_IgnoreAndReturn(false);
    ow_xfer_IgnoreAndReturn(OW_ERR_NONE);

    api_ds18b20_inicializar();

    TEST_ASSERT_NOT_NULL(captured_callback);

    ow_callback_Expect(&g_ds18b20.one_wire);

    captured_callback(&htim2);
}

void test_api_ds18b20_iniciar(void)
{
    ow_init_t init = {0};
    ow_init_Expect(&ds18.one_wire, &init);

    api_ds18b20_iniciar(&ds18, &init);

    TEST_ASSERT_EQUAL(DS18B20_CNV_TIM_12, ds18.tiempo_cnv);
}

void test_api_ds18b20_esta_ocupado(void)
{
    ow_is_busy_ExpectAndReturn(&ds18.one_wire, true);

    TEST_ASSERT_TRUE(api_ds18b20_esta_ocupado(&ds18));
}

void test_api_ds18b20_leer_ultimo_error(void)
{
    ow_last_error_ExpectAndReturn(&ds18.one_wire, OW_ERR_BUS);

    TEST_ASSERT_EQUAL(OW_ERR_BUS, api_ds18b20_leer_ultimo_error(&ds18));
}

void test_api_ds18b20_actualizar_rom_id(void)
{
    ow_update_rom_id_ExpectAndReturn(&ds18.one_wire, OW_ERR_NONE);

    TEST_ASSERT_EQUAL(OW_ERR_NONE, api_ds18b20_actualizar_rom_id(&ds18));
}

void test_api_ds18b20_iniciar_conversion(void)
{
    api_ds18b20_port_obtener_tiempo_ExpectAndReturn(1000);

    ow_xfer_ExpectAndReturn(&ds18.one_wire, DS18B20_CMD_CONV, NULL, 0, 0,
                            OW_ERR_NONE);

    ow_err_t err = api_ds18b20_iniciar_conversion(&ds18);

    TEST_ASSERT_EQUAL(OW_ERR_NONE, err);
    TEST_ASSERT_EQUAL(1000, ds18.ds18b20_tiempo_inicio);
}

void test_api_ds18b20_actualizar_mef(void)
{
    // Estado 0
    api_ds18b20_port_obtener_tiempo_ExpectAndReturn(1000);
    ow_xfer_ExpectAndReturn(&ds18.one_wire, DS18B20_CMD_CONV, NULL, 0, 0,
                            OW_ERR_NONE);

    api_ds18b20_actualizar_mef();

    // Estado 1
    api_ds18b20_port_obtener_tiempo_ExpectAndReturn(2000);
    ow_xfer_ExpectAndReturn(&ds18.one_wire, DS18B20_CMD_READ, NULL, 0, 9,
                            OW_ERR_NONE);

    api_ds18b20_actualizar_mef();

    // Estado 2
    ow_is_busy_IgnoreAndReturn(false);

    ow_read_resp_StubWithCallback(ow_read_resp_cb);
    ow_crc_ExpectAnyArgsAndReturn(0);

    api_lcd_posicion_cursor_Expect(3, 0);
    api_lcd_escribir_texto_ExpectAnyArgs();
    api_lcd_posicion_cursor_Expect(3, 5);
    api_lcd_escribir_temp_ds18_ExpectAnyArgs();
    api_lcd_enviar_dato_ExpectAnyArgs();
    api_lcd_enviar_dato_ExpectAnyArgs();
    api_confort_termico_prediccion_ExpectAnyArgs();

    api_ds18b20_actualizar_mef();
}

void test_api_ds18b20_escribir_config_12bits(void)
{
    api_ds18b20_config_t config = {
        .alarm_high = 30, .alarm_low = 10, .cnv_bit = DS18B20_CNV_BIT_12};

    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);

    ow_err_t err = api_ds18b20_escribir_config(&ds18, &config);

    TEST_ASSERT_EQUAL(OW_ERR_NONE, err);
    TEST_ASSERT_EQUAL(DS18B20_CNV_TIM_12, ds18.tiempo_cnv);
}

void test_api_ds18b20_escribir_config_bits(void)
{
    api_ds18b20_config_t config = {.alarm_high = 30, .alarm_low = 10};

    config.cnv_bit = DS18B20_CNV_BIT_9;
    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);
    api_ds18b20_escribir_config(&ds18, &config);
    TEST_ASSERT_EQUAL(DS18B20_CNV_TIM_9, ds18.tiempo_cnv);

    config.cnv_bit = DS18B20_CNV_BIT_10;
    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);
    api_ds18b20_escribir_config(&ds18, &config);
    TEST_ASSERT_EQUAL(DS18B20_CNV_TIM_10, ds18.tiempo_cnv);

    config.cnv_bit = DS18B20_CNV_BIT_11;
    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);
    api_ds18b20_escribir_config(&ds18, &config);
    TEST_ASSERT_EQUAL(DS18B20_CNV_TIM_11, ds18.tiempo_cnv);
}

void test_api_ds18b20_escribir_config_alarm_limits(void)
{
    api_ds18b20_config_t config = {
        .alarm_high = 125, .alarm_low = -55, .cnv_bit = DS18B20_CNV_BIT_12};

    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);

    api_ds18b20_escribir_config(&ds18, &config);

    TEST_ASSERT_EQUAL(125, config.alarm_high);
    TEST_ASSERT_EQUAL(-55, config.alarm_low);
}

void test_api_ds18b20_leer_temp_ok(void)
{
    uint8_t data[9] = {0x50, 0x05, 0, 0, 0x7F, 0, 0, 0, 0};
    memcpy(fake_data, data, 9);

    ow_read_resp_StubWithCallback(ow_read_resp_cb);
    ow_crc_ExpectAnyArgsAndReturn(0);

    int16_t temp = api_ds18b20_leer_temp_celsius(&ds18);

    TEST_ASSERT_NOT_EQUAL(API_DS18B20_ERROR, temp);
}

void test_api_ds18b20_leer_temp_length_error(void)
{
    ow_read_resp_ExpectAnyArgsAndReturn(0);

    int16_t temp = api_ds18b20_leer_temp_celsius(&ds18);

    TEST_ASSERT_EQUAL(API_DS18B20_ERROR, temp);
}

void test_api_ds18b20_leer_temp_negativa(void)
{
    uint8_t data[9] = {0x5E, 0xFF, 0, 0, 0x60, 0, 0, 0, 0x00};
    memcpy(fake_data, data, 9);

    ow_read_resp_StubWithCallback(ow_read_resp_cb);
    ow_crc_ExpectAnyArgsAndReturn(0x00);

    int16_t temp = api_ds18b20_leer_temp_celsius(&ds18);

    TEST_ASSERT_EQUAL_INT16(-1012, temp);
}

void test_api_ds18b20_resolucion_10_bits(void)
{

    uint8_t data[9] = {0x04, 0x00, 0, 0, 0x20, 0, 0, 0, 0xAA};
    memcpy(fake_data, data, 9);

    ow_read_resp_StubWithCallback(ow_read_resp_cb);
    ow_crc_ExpectAnyArgsAndReturn(0xAA);

    int16_t temp = api_ds18b20_leer_temp_celsius(&ds18);

    TEST_ASSERT_EQUAL_INT16(25, temp);
}

void test_api_ds18b20_resolucion_11_bits(void)
{

    uint8_t data[9] = {0x02, 0x00, 0, 0, 0x40, 0, 0, 0, 0xBB};
    memcpy(fake_data, data, 9);

    ow_read_resp_StubWithCallback(ow_read_resp_cb);
    ow_crc_ExpectAnyArgsAndReturn(0xBB);

    int16_t temp = api_ds18b20_leer_temp_celsius(&ds18);

    TEST_ASSERT_EQUAL_INT16(12, temp);
}

void test_api_ds18b20_resolucion_default(void)
{

    uint8_t data[9] = {0};
    memcpy(fake_data, data, 9);

    ow_read_resp_StubWithCallback(ow_read_resp_cb);
    ow_crc_ExpectAnyArgsAndReturn(0x00);

    int16_t temp = api_ds18b20_leer_temp_celsius(&ds18);

    TEST_ASSERT_EQUAL_INT16(0, temp);
}

void test_api_ds18b20_escribir_config_limite_superior(void)
{

    api_ds18b20_config_t config = {
        .alarm_high = 126, .alarm_low = 127, .cnv_bit = DS18B20_CNV_BIT_12};

    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);

    api_ds18b20_escribir_config(&ds18, &config);

    TEST_ASSERT_EQUAL_INT8(125, config.alarm_high);
    TEST_ASSERT_EQUAL_INT8(125, config.alarm_low);
}

void test_api_ds18b20_escribir_config_limite_inferior(void)
{

    api_ds18b20_config_t config = {
        .alarm_high = -56, .alarm_low = -100, .cnv_bit = DS18B20_CNV_BIT_9};

    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);

    api_ds18b20_escribir_config(&ds18, &config);

    TEST_ASSERT_EQUAL_INT8(-55, config.alarm_high);
    TEST_ASSERT_EQUAL_INT8(-55, config.alarm_low);
}

void test_api_ds18b20_leer_temp_crc_error(void)
{
    ow_read_resp_StubWithCallback(ow_read_resp_cb);
    ow_crc_ExpectAnyArgsAndReturn(1);

    int16_t temp = api_ds18b20_leer_temp_celsius(&ds18);

    TEST_ASSERT_EQUAL(API_DS18B20_ERROR, temp);
}

void test_api_ds18b20_leer_temp_fahrenheit(void)
{
    int16_t temp = api_ds18b20_leer_temp_fahrenheit(1000);

    TEST_ASSERT_EQUAL(5000, temp);
}

void test_api_ds18b20_leer_temp_fahrenheit_error(void)
{
    int16_t temp = api_ds18b20_leer_temp_fahrenheit(API_DS18B20_ERROR);

    TEST_ASSERT_EQUAL(API_DS18B20_ERROR, temp);
}

void test_api_ds18_mef_fahrenheit_fija(void)
{

    g_estado_ds18b20 = 0;
    api_ds18b20_port_obtener_tiempo_ExpectAndReturn(100);
    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);
    api_ds18b20_actualizar_fahrenheit_mef();

    api_ds18b20_port_obtener_tiempo_ExpectAndReturn(2000);
    ow_xfer_ExpectAnyArgsAndReturn(OW_ERR_NONE);
    api_ds18b20_actualizar_fahrenheit_mef();

    ow_is_busy_ExpectAndReturn(&g_ds18b20.one_wire, false);

    ow_read_resp_StubWithCallback(ow_read_resp_cb);
    uint8_t data_25c[9] = {0x90, 0x01, 0, 0, 0, 0, 0, 0, 0};
    ow_crc_ExpectAnyArgsAndReturn(0);

    api_lcd_posicion_cursor_Expect(3, 0);

    api_lcd_escribir_texto_ExpectAnyArgs();

    api_lcd_posicion_cursor_Expect(3, 5);

    api_lcd_escribir_temp_ds18_ExpectAnyArgs();

    api_lcd_enviar_dato_Expect(API_DS18B20_SIMBOLO_GRADOS);
    api_lcd_enviar_dato_Expect('F');

    api_confort_termico_prediccion_fahrenheit_ExpectAnyArgs();

    api_ds18b20_actualizar_fahrenheit_mef();

    TEST_ASSERT_EQUAL(0, g_estado_ds18b20);
}

void test_api_ds18b20_ult_resolucion(void)
{
    ds18.resolucion_ultima = DS18B20_CNV_BIT_11;

    TEST_ASSERT_EQUAL(DS18B20_CNV_BIT_11, api_ds18b20_ult_resolucion(&ds18));
}

void test_mef_celsius_rama_falsa_estado_1(void)
{
    g_estado_ds18b20 = 1;

    g_ds18b20.ds18b20_tiempo_inicio = 5000;
    api_ds18b20_port_obtener_tiempo_IgnoreAndReturn(5000);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_escribir_temp_ds18_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_confort_termico_prediccion_Ignore();
    ow_read_resp_IgnoreAndReturn(0);
    ow_xfer_IgnoreAndReturn(OW_ERR_NONE);

    api_ds18b20_actualizar_mef();

    TEST_ASSERT_EQUAL(1, g_estado_ds18b20);
}

void test_mef_celsius_rama_falsa_estado_2(void)
{
    g_estado_ds18b20 = 2;

    ow_is_busy_IgnoreAndReturn(true);

    api_ds18b20_port_obtener_tiempo_IgnoreAndReturn(0);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_escribir_temp_ds18_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_confort_termico_prediccion_Ignore();
    ow_read_resp_IgnoreAndReturn(0);
    ow_xfer_IgnoreAndReturn(OW_ERR_NONE);

    api_ds18b20_actualizar_mef();

    TEST_ASSERT_EQUAL(2, g_estado_ds18b20);
}

void test_mef_fahrenheit_rama_falsa_estado_1(void)
{
    g_estado_ds18b20 = 1;
    g_ds18b20.ds18b20_tiempo_inicio = 5000;

    api_ds18b20_port_obtener_tiempo_IgnoreAndReturn(5000);

    ow_is_busy_IgnoreAndReturn(false);
    ow_xfer_IgnoreAndReturn(OW_ERR_NONE);
    ow_read_resp_IgnoreAndReturn(0);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_escribir_temp_ds18_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_confort_termico_prediccion_fahrenheit_Ignore();

    api_ds18b20_actualizar_fahrenheit_mef();

    TEST_ASSERT_EQUAL(1, g_estado_ds18b20);
}

void test_mef_fahrenheit_rama_falsa_estado_2(void)
{
    g_estado_ds18b20 = 2;

    ow_is_busy_IgnoreAndReturn(true);

    api_ds18b20_port_obtener_tiempo_IgnoreAndReturn(0);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_escribir_temp_ds18_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_confort_termico_prediccion_fahrenheit_Ignore();
    ow_read_resp_IgnoreAndReturn(0);
    ow_xfer_IgnoreAndReturn(OW_ERR_NONE);

    api_ds18b20_actualizar_fahrenheit_mef();

    TEST_ASSERT_EQUAL(2, g_estado_ds18b20);
}

void test_mef_celsius_espera_estado_1(void)
{
    g_estado_ds18b20 = 1;
    g_ds18b20.ds18b20_tiempo_inicio = 1000;
    api_ds18b20_port_obtener_tiempo_IgnoreAndReturn(0);

    ow_xfer_IgnoreAndReturn(OW_ERR_NONE);
    ow_is_busy_IgnoreAndReturn(false);
    ow_read_resp_IgnoreAndReturn(0);
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_escribir_temp_ds18_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_confort_termico_prediccion_Ignore();

    api_ds18b20_actualizar_mef();
    TEST_ASSERT_EQUAL(1, g_estado_ds18b20);
}

void test_mef_celsius_espera_estado_2(void)
{
    g_estado_ds18b20 = 2;

    ow_is_busy_IgnoreAndReturn(true);

    api_ds18b20_port_obtener_tiempo_IgnoreAndReturn(0);
    api_lcd_posicion_cursor_Ignore();

    api_ds18b20_actualizar_mef();
    TEST_ASSERT_EQUAL(2, g_estado_ds18b20);
}

void test_mef_fahrenheit_espera_estado_1(void)
{
    g_estado_ds18b20 = 1;

    g_ds18b20.ds18b20_tiempo_inicio = 1000;
    api_ds18b20_port_obtener_tiempo_IgnoreAndReturn(0);

    ow_xfer_IgnoreAndReturn(OW_ERR_NONE);
    ow_is_busy_IgnoreAndReturn(false);
    ow_read_resp_IgnoreAndReturn(0);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_escribir_temp_ds18_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_confort_termico_prediccion_fahrenheit_Ignore();

    api_ds18b20_actualizar_fahrenheit_mef();

    TEST_ASSERT_EQUAL(1, g_estado_ds18b20);
}

void test_mef_fahrenheit_espera_estado_2(void)
{
    g_estado_ds18b20 = 2;
    ow_is_busy_IgnoreAndReturn(true);

    api_ds18b20_port_obtener_tiempo_IgnoreAndReturn(0);
    ow_xfer_IgnoreAndReturn(OW_ERR_NONE);
    ow_read_resp_IgnoreAndReturn(0);
    api_lcd_posicion_cursor_Ignore();

    api_ds18b20_actualizar_fahrenheit_mef();
    TEST_ASSERT_EQUAL(2, g_estado_ds18b20);
}
