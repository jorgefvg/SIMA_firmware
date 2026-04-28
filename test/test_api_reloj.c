#include "unity.h"
#include "api_reloj.h"

#include "mock_api_reloj_port.h"
#include "mock_api_lcd.h"
#include "mock_api_debounce.h"
#include "mock_api_encoder.h"
#include "mock_api_bme280.h"
#include "mock_api_ds18b20.h"
#include "mock_api_confort_termico.h"

extern uint8_t g_estado_reloj;

/* ====== CLON DE VARIABLES STATIC ====== */
uint8_t test_g_estado_reloj;
bool g_idioma_actual = 0;
static api_reloj_t reloj_test;

void setUp(void)
{
    test_g_estado_reloj = CONFIGURAR_DIA_ESP;
}

void tearDown(void)
{
}

void test_inicializar(void)
{
    api_reloj_inicializar();
    TEST_ASSERT_TRUE(1);
}

void test_leer(void)
{
    api_reloj_t reloj;
    api_reloj_port_leer_calendario_Expect(&reloj);

    api_reloj_leer(&reloj);
}

void test_escribir(void)
{
    api_reloj_t reloj = {0};
    api_reloj_port_escribir_calendario_Expect(reloj);

    api_reloj_escribir(reloj);
}

void test_mef_boton_presionado(void)
{
    api_reloj_t reloj = {0};

    api_reloj_port_leer_calendario_Expect(&reloj);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_activar_cursor_Ignore();

    api_debounce_leer_boton_IgnoreAndReturn(PRESIONADO);

    api_ds18b20_actualizar_mef_Ignore();
    api_bme280_actualizar_datos_Ignore();
    api_bme280_presentar_temp_hum_Ignore();

    api_reloj_inicializar();
    api_reloj_actualizar_mef(&reloj);
}

void test_mef_boton_largo(void)
{
    api_reloj_t reloj = {0};

    api_reloj_port_leer_calendario_Expect(&reloj);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_escribir_texto_Ignore();

    api_debounce_leer_boton_IgnoreAndReturn(PRES_LARGO_TIEMPO);

    api_ds18b20_actualizar_mef_Ignore();
    api_bme280_actualizar_datos_Ignore();
    api_bme280_presentar_temp_hum_Ignore();

    api_reloj_inicializar();
    api_reloj_actualizar_mef(&reloj);
}

void test_configurar_hora_der(void)
{
    api_reloj_t reloj = {.hora = 0x10};

    api_encoder_leer_ExpectAndReturn(DER);
    api_debounce_leer_boton_IgnoreAndReturn(0);

    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();

    configurar_hora(&reloj);
}

void test_configurar_hora_izq(void)
{
    api_reloj_t reloj = {.hora = 0x10};

    api_encoder_leer_ExpectAndReturn(IZQ);
    api_debounce_leer_boton_IgnoreAndReturn(0);

    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();

    configurar_hora(&reloj);
}

void test_incrementar(void)
{
    uint8_t v = 0x09;
    incrementar_valor(&v, 0, 9);
    TEST_ASSERT_EQUAL(0x00, v);
}

void test_decrementar(void)
{
    uint8_t v = 0x00;
    decrementar_valor(&v, 0, 9);
    TEST_ASSERT_EQUAL(0x09, v);
}

void test_buscar_ok(void)
{
    uint8_t arr[] = {1, 2, 3};
    TEST_ASSERT_EQUAL(1, buscar_indice_valor(arr, 2, 3));
}

void test_buscar_fail(void)
{
    uint8_t arr[] = {1, 2, 3};
    TEST_ASSERT_EQUAL(255, buscar_indice_valor(arr, 5, 3));
}

void test_bcd(void)
{
    TEST_ASSERT_EQUAL(25, convertir_bcd_a_dec(0x25));
}

void test_mef_PRESENTARTEMP_case(void)
{
    api_reloj_t reloj = {0};

    test_g_estado_reloj = PRESENTARTEMP;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();

    api_reloj_actualizar_mef(&reloj);
}

void test_mef_CONFIGURAR_DIA_ESP_case(void)
{
    api_reloj_t reloj = {0};
    test_g_estado_reloj = CONFIGURAR_DIA_ESP;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);

    api_reloj_actualizar_mef(&reloj);
}

void test_mef_CONFIGURAR_DIA_ENG_case(void)
{
    api_reloj_t reloj = {0};
    test_g_estado_reloj = CONFIGURAR_DIA_ENG;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);

    api_reloj_actualizar_mef(&reloj);
}

void test_mef_CONFIGURAR_MES_ESP_case(void)
{
    api_reloj_t reloj = {0};
    test_g_estado_reloj = CONFIGURAR_MES_ESP;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);

    api_reloj_actualizar_mef(&reloj);
}

void test_mef_CONFIGURAR_MES_ENG_case(void)
{
    api_reloj_t reloj = {0};
    test_g_estado_reloj = CONFIGURAR_MES_ENG;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);

    api_reloj_actualizar_mef(&reloj);
}

void test_mef_CONFIGURAR_ANIO_case(void)
{
    api_reloj_t reloj = {0};
    test_g_estado_reloj = CONFIGURAR_ANIO;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);

    api_reloj_actualizar_mef(&reloj);
}

void test_mef_CONFIGURAR_MIN_case(void)
{
    api_reloj_t reloj = {0};
    test_g_estado_reloj = CONFIGURAR_MIN;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);

    api_reloj_actualizar_mef(&reloj);
}

void test_mef_CONFIGURAR_SEG_case(void)
{
    api_reloj_t reloj = {0};
    test_g_estado_reloj = CONFIGURAR_SEG;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);

    api_reloj_actualizar_mef(&reloj);
}

void test_mef_MENU_IDIOMA_case(void)
{
    api_reloj_t reloj = {0};
    test_g_estado_reloj = CONFIGURAR_IDIOMA_INI;

    api_lcd_limpiar_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);

    api_reloj_actualizar_mef(&reloj);
}

void test_presentar_temp_rtc_lcd_esp(void)
{
    api_reloj_port_temp_t temp = {25, 0};

    api_reloj_port_leer_temperatura_ExpectAndReturn(temp);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_ascii_Ignore();
    api_lcd_enviar_dato_Ignore();

    g_idioma_actual = 0;

    presentar_temp_rtc_lcd(0);
}

void test_presentar_temp_rtc_lcd_eng(void)
{
    api_reloj_port_temp_t temp = {25, 0};

    api_reloj_port_leer_temperatura_ExpectAndReturn(temp);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_ascii_Ignore();
    api_lcd_enviar_dato_Ignore();

    g_idioma_actual = 1;

    presentar_temp_rtc_lcd(0);
}

void test_presentar_fecha_lcd_linea2_eng(void)
{
    api_reloj_t reloj = {.dia = 0x10, .mes = 0x05, .anio = 0x24};

    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();

    g_idioma_actual = 1;

    presentar_fecha_lcd(&reloj, 0, LINEA_2);
}

void test_presentar_hora_linea1(void)
{
    api_reloj_t reloj = {.hora = 0x12, .min = 0x34, .seg = 0x56};

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();

    presentar_hora_lcd(&reloj, 0, 1);
}

void test_gestionar_temp_boton_presionado_esp(void)
{
    api_reloj_t reloj = {.seg = 0};

    api_reloj_port_leer_calendario_Ignore();

    api_reloj_port_temp_t temp = {25, 0};
    api_reloj_port_leer_temperatura_IgnoreAndReturn(temp);

    api_lcd_enviar_bcd_Ignore();
    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_ascii_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_activar_cursor_Ignore();

    api_debounce_leer_boton_IgnoreAndReturn(PRESIONADO);

    g_idioma_actual = 0;

    gestionar_visualizacion_temp_rtc(&reloj);
}

void test_gestionar_temp_boton_largo(void)
{
    api_reloj_t reloj = {.seg = 0};

    api_reloj_port_leer_calendario_Ignore();

    api_reloj_port_temp_t temp = {25, 0};
    api_reloj_port_leer_temperatura_IgnoreAndReturn(temp);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_ascii_Ignore();
    api_lcd_enviar_dato_Ignore();

    api_debounce_leer_boton_IgnoreAndReturn(PRES_LARGO_TIEMPO);

    gestionar_visualizacion_temp_rtc(&reloj);
}

void test_gestionar_temp_seg_9(void)
{
    api_reloj_t reloj = {.seg = 9};

    api_reloj_port_leer_calendario_Ignore();

    api_reloj_port_temp_t temp = {25, 0};
    api_reloj_port_leer_temperatura_IgnoreAndReturn(temp);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_ascii_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_limpiar_Ignore();

    api_debounce_leer_boton_IgnoreAndReturn(0);

    gestionar_visualizacion_temp_rtc(&reloj);
}

void test_configurar_dia_esp_boton(void)
{
    api_reloj_t reloj = {.dia = 0x30, .mes = FEBRERO};

    api_lcd_fijar_linea_superior_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(PRESIONADO);
    api_encoder_leer_IgnoreAndReturn(0);

    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();

    configurar_dia_espanol(&reloj);
}

void test_configurar_dia_espanol_IncrementarDia(void)
{
    api_reloj_t reloj = {.dia = 10, .mes = ENERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);
    api_lcd_fijar_linea_superior_Ignore();
    api_encoder_leer_IgnoreAndReturn(0);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();

    configurar_dia_espanol(&reloj);

    TEST_ASSERT_EQUAL_UINT8(17, reloj.dia);
}

void test_configurar_dia_espanol_SaltoFebreroAMarzo(void)
{
    api_reloj_t reloj = {.dia = 0x30, .mes = FEBRERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA);
    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);
    api_encoder_leer_ExpectAndReturn(0);
    api_lcd_fijar_linea_superior_Ignore();
    api_encoder_leer_IgnoreAndReturn(0);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();

    configurar_dia_espanol(&reloj);

    TEST_ASSERT_EQUAL_UINT8(MARZO, reloj.mes);
}

void test_configurar_mes_espanol_Boton_Bisiesto(void)
{
    api_reloj_t reloj = {.dia = 0x29, .mes = FEBRERO, .anio = 1};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_MES);
    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);
    api_lcd_fijar_linea_superior_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_encoder_leer_IgnoreAndReturn(0);

    configurar_mes_espanol(&reloj);

    TEST_ASSERT_EQUAL_UINT8(4, reloj.anio);
}

void test_configurar_mes_espanol_Encoder_Dia31(void)
{
    api_reloj_t reloj = {.dia = 0x31, .mes = ENERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_MES);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);
    api_lcd_fijar_linea_superior_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();

    configurar_mes_espanol(&reloj);

    TEST_ASSERT_EQUAL_UINT8(MARZO, reloj.mes);
}

void test_configurar_mes_espanol_Encoder_Dia30_SaltaFebrero(void)
{

    api_reloj_t reloj = {.dia = 0x30, .mes = ENERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_MES);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);
    api_lcd_fijar_linea_superior_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();

    configurar_mes_espanol(&reloj);

    TEST_ASSERT_EQUAL_UINT8(MARZO, reloj.mes);
}

void test_configurar_mes_espanol_Encoder_Dia30(void)
{
    api_reloj_t reloj = {.dia = 0x1, .mes = ENERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_MES);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(IZQ);
    api_lcd_fijar_linea_superior_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(0);
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();

    configurar_mes_espanol(&reloj);

    TEST_ASSERT_EQUAL_UINT8(DICIEMBRE, reloj.mes);
}

void setup_ignores_lcd(void)
{
    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
}

void test_configurar_dia_ingles_BotonPresionado(void)
{
    api_reloj_t reloj = {.dia = 10, .mes = ENERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA_ING);
    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);
    setup_ignores_lcd();
    api_encoder_leer_IgnoreAndReturn(0);

    configurar_dia_ingles(&reloj);
}

void test_configurar_dia_ingles_Incrementar_Mes31(void)
{
    api_reloj_t reloj = {.dia = 31, .mes = ENERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA_ING);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_lcd();

    configurar_dia_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(38, reloj.dia);
}

void test_configurar_dia_ingles_Incrementar_Febrero(void)
{
    api_reloj_t reloj = {.dia = 29, .mes = FEBRERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA_ING);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_lcd();

    configurar_dia_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(36, reloj.dia);
}

void test_configurar_dia_ingles_Incrementar_Mes30(void)
{
    api_reloj_t reloj = {.dia = 30, .mes = ABRIL};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA_ING);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_lcd();

    configurar_dia_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(37, reloj.dia);
}

void test_configurar_dia_ingles_Decrementar_Mes31(void)
{
    api_reloj_t reloj = {.dia = 1, .mes = AGOSTO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA_ING);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_lcd();

    configurar_dia_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(49, reloj.dia);
}

void test_configurar_dia_ingles_Decrementar_Febrero(void)
{
    api_reloj_t reloj = {.dia = 1, .mes = FEBRERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA_ING);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_lcd();

    configurar_dia_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(41, reloj.dia);
}

void test_configurar_dia_ingles_Decrementar_Mes30(void)
{
    api_reloj_t reloj = {.dia = 1, .mes = NOVIEMBRE};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_FECHA_ING);
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_lcd();

    configurar_dia_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(48, reloj.dia);
}

void setup_ignores_reloj(void)
{
    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
}

void test_configurar_mes_ingles_Boton_CorrigeDia31_a_30(void)
{
    api_reloj_t reloj = {.dia = 0x31, .mes = JUNIO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_MES_ING);
    api_debounce_leer_boton_IgnoreAndReturn(PRESIONADO);
    setup_ignores_reloj();
    api_encoder_leer_IgnoreAndReturn(0);

    configurar_mes_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(0x30, reloj.dia);
}

void test_configurar_mes_ingles_Boton_NoCorrigeDiaValido(void)
{
    api_reloj_t reloj = {.dia = 0x31, .mes = ENERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_MES_ING);
    api_debounce_leer_boton_IgnoreAndReturn(PRESIONADO);
    setup_ignores_reloj();
    api_encoder_leer_IgnoreAndReturn(0);

    configurar_mes_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(0x31, reloj.dia);
}

void test_configurar_mes_ingles_Encoder_Derecha(void)
{
    api_reloj_t reloj = {.dia = 15, .mes = MAYO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_MES_ING);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_reloj();

    configurar_mes_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(JUNIO, reloj.mes);
}

void test_configurar_mes_ingles_Encoder_Izquierda_Limite(void)
{
    api_reloj_t reloj = {.dia = 15, .mes = ENERO};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_MES_ING);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_reloj();

    configurar_mes_ingles(&reloj);

    TEST_ASSERT_EQUAL_UINT8(DICIEMBRE, reloj.mes);
}

void setup_ignores_anio(void)
{
    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
}

void test_configurar_anio_Boton_CambiaEstado(void)
{
    api_reloj_t reloj = {.anio = 26};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_ANIO);
    api_debounce_leer_boton_IgnoreAndReturn(PRESIONADO);
    setup_ignores_anio();
    api_encoder_leer_IgnoreAndReturn(0);

    configurar_anio(&reloj);
}

void test_configurar_anio_Encoder_Derecha_Normal(void)
{
    api_reloj_t reloj = {.dia = 0x15, .mes = ENERO, .anio = 23};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_ANIO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_anio();

    configurar_anio(&reloj);

    TEST_ASSERT_EQUAL_UINT8(24, reloj.anio);
}

void test_configurar_anio_Encoder_Derecha_BuscaBisiesto(void)
{

    api_reloj_t reloj = {.dia = 0x29, .mes = FEBRERO, .anio = 24};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_ANIO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_anio();

    configurar_anio(&reloj);

    TEST_ASSERT_EQUAL_UINT8(32, reloj.anio);
}

void test_configurar_anio_Encoder_Izquierda_Normal(void)
{
    api_reloj_t reloj = {.dia = 0x10, .mes = MARZO, .anio = 26};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_ANIO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_anio();

    configurar_anio(&reloj);

    TEST_ASSERT_EQUAL_UINT8(25, reloj.anio);
}

void test_configurar_anio_Encoder_Izquierda_BuscaBisiesto(void)
{
    api_reloj_t reloj = {.dia = 0x29, .mes = FEBRERO, .anio = 24};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_ANIO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_anio();

    configurar_anio(&reloj);

    TEST_ASSERT_EQUAL_UINT8(20, reloj.anio);
}

void test_configurar_anio_Encoder_Derecha_LimiteMax(void)
{
    api_reloj_t reloj = {.dia = 0x01, .mes = ENERO, .anio = 99};

    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_ANIO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_anio();

    configurar_anio(&reloj);

    TEST_ASSERT_EQUAL_UINT8(100, reloj.anio);
}

void setup_ignores_minutos(void)
{
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
}

void test_configurar_minutos_Boton_CambiaEstado(void)
{
    api_reloj_t reloj = {.min = 30};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_MINUTO);
    api_debounce_leer_boton_IgnoreAndReturn(PRESIONADO);
    setup_ignores_minutos();
    api_encoder_leer_IgnoreAndReturn(0);

    configurar_minutos(&reloj);
}

void test_configurar_minutos_Encoder_Derecha_Incremento(void)
{
    api_reloj_t reloj = {.min = 45};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_MINUTO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_minutos();

    configurar_minutos(&reloj);

    TEST_ASSERT_EQUAL_UINT8(52, reloj.min);
}

void test_configurar_minutos_Encoder_Derecha_LimiteMax(void)
{
    api_reloj_t reloj = {.min = API_RELOJ_MINUTOS_MAX};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_MINUTO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_minutos();

    configurar_minutos(&reloj);

    TEST_ASSERT_EQUAL_UINT8(66, reloj.min);
}

void test_configurar_minutos_Encoder_Izquierda_Decremento(void)
{
    api_reloj_t reloj = {.min = 10};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_MINUTO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_minutos();

    configurar_minutos(&reloj);

    TEST_ASSERT_EQUAL_UINT8(9, reloj.min);
}

void test_configurar_minutos_Encoder_Izquierda_LimiteMin(void)
{
    api_reloj_t reloj = {.min = API_RELOJ_MINUTOS_MIN};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_MINUTO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_minutos();

    configurar_minutos(&reloj);

    TEST_ASSERT_EQUAL_UINT8(89, reloj.min);
}

void setup_ignores_segundos(void)
{
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
}

void test_configurar_segundos_Boton_GuardaYFinaliza(void)
{
    api_reloj_t reloj = {.seg = 15, .min = 30, .hora = 12};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_SEGUNDO);
    api_debounce_leer_boton_IgnoreAndReturn(PRESIONADO);
    api_lcd_desactivar_cursor_Expect();
    api_reloj_port_escribir_calendario_Ignore();
    api_reloj_escribir(reloj);
    api_lcd_desactivar_cursor_Ignore();

    setup_ignores_segundos();
    api_encoder_leer_IgnoreAndReturn(0);

    configurar_segundos(&reloj);
}

void test_configurar_segundos_Encoder_Derecha_Limite(void)
{
    api_reloj_t reloj = {.seg = API_RELOJ_SEGUNDOS_MAX};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_SEGUNDO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_segundos();

    configurar_segundos(&reloj);

    TEST_ASSERT_EQUAL_UINT8(66, reloj.seg);
}

void test_configurar_segundos_Encoder_Izquierda_Limite(void)
{
    api_reloj_t reloj = {.seg = API_RELOJ_SEGUNDOS_MIN};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_SEGUNDO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(IZQ);
    setup_ignores_segundos();

    configurar_segundos(&reloj);

    TEST_ASSERT_EQUAL_UINT8(89, reloj.seg);
}

void test_configurar_segundos_Encoder_Derecha_Normal(void)
{
    api_reloj_t reloj = {.seg = 10};

    api_lcd_fijar_linea_inferior_Expect(API_RELOJ_POS_SEGUNDO);
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_encoder_leer_IgnoreAndReturn(DER);
    setup_ignores_segundos();

    configurar_segundos(&reloj);

    TEST_ASSERT_EQUAL_UINT8(17, reloj.seg);
}

void test_mostrar_menu_idioma_Inicializacion(void)
{
    api_lcd_limpiar_Expect();
    api_lcd_fijar_linea_superior_Expect(API_RELOJ_POS_IDIOMA);
    api_lcd_escribir_texto_ExpectWithArray((uint8_t *)"IDIOMA", 7);

    api_lcd_fijar_linea_inferior_Expect(0);
    api_lcd_escribir_texto_ExpectWithArray((uint8_t *)"  ESP      ENG  ", 17);

    api_lcd_fijar_linea_inferior_Expect(1);
    api_lcd_enviar_dato_Expect('>');

    mostrar_menu_idioma();
}

void test_procesar_seleccion_idioma_BotonPresionado(void)
{
    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);
    api_lcd_desactivar_cursor_Expect();
    api_lcd_limpiar_Expect();

    api_encoder_leer_IgnoreAndReturn(0);

    procesar_seleccion_idioma();
}

void test_procesar_seleccion_idioma_EncoderDerecha(void)
{

    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);

    api_lcd_fijar_linea_inferior_Expect(1);
    api_lcd_enviar_dato_Expect(' ');

    api_lcd_fijar_linea_inferior_Expect(10);
    api_lcd_enviar_dato_Expect('>');

    procesar_seleccion_idioma();
}

void test_procesar_seleccion_idioma_EncoderIzquierda(void)
{

    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(IZQ);

    api_lcd_fijar_linea_inferior_Expect(1);
    api_lcd_enviar_dato_Expect('>');

    api_lcd_fijar_linea_inferior_Expect(10);
    api_lcd_enviar_dato_Expect(' ');

    procesar_seleccion_idioma();
}

void test_procesar_seleccion_idioma_LimiteIzquierda(void)
{

    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(IZQ);

    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_dato_Ignore();

    procesar_seleccion_idioma();
}

void test_procesar_menu_Boton_SeleccionaCooling(void)
{

    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);
    api_lcd_limpiar_Expect();

    procesar_seleccion_menu();
}

void test_procesar_menu_Boton_SeleccionaRegion(void)
{

    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);
    api_lcd_limpiar_Expect();

    procesar_seleccion_menu();
}

void test_procesar_menu_Boton_SeleccionaEscala(void)
{
    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);
    api_lcd_limpiar_Expect();

    procesar_seleccion_menu();
}

void test_procesar_menu_EncoderDerecha(void)
{
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_posicion_cursor_Ignore();

    procesar_seleccion_menu();
}

void test_procesar_menu_EncoderIzquierda_Limite(void)
{

    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(IZQ);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_posicion_cursor_Ignore();

    procesar_seleccion_menu();
}

void test_mostrar_menu_cooling_Inicializacion(void)
{
    api_lcd_limpiar_Expect();

    api_lcd_posicion_cursor_Expect(0, 0);
    api_lcd_escribir_texto_Ignore();
    api_lcd_posicion_cursor_Expect(1, 1);
    api_lcd_escribir_texto_Ignore();
    api_lcd_posicion_cursor_Expect(2, 1);
    api_lcd_escribir_texto_Ignore();
    api_lcd_posicion_cursor_Expect(3, 1);
    api_lcd_escribir_texto_Ignore();

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    mostrar_menu_cooling();
}

void test_actualizar_cursor_cooling_MueveCursorAlIndice1(void)
{

    api_lcd_posicion_cursor_Expect(1, 0);
    api_lcd_enviar_dato_Expect(0x3E);

    api_lcd_posicion_cursor_Expect(2, 0);
    api_lcd_enviar_dato_Expect(0x20);

    api_lcd_posicion_cursor_Expect(3, 0);
    api_lcd_enviar_dato_Expect(0x20);

    actualizar_cursor_cooling();
}

void test_procesar_seleccion_cooling_BotonGuardaValor(void)
{
    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);

    api_confort_termico_poner_valor_cooling_Expect(0x00);

    api_lcd_limpiar_Expect();

    procesar_seleccion_cooling();
}

void test_procesar_seleccion_cooling_EncoderDerecha(void)
{
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    procesar_seleccion_cooling();
}

void test_procesar_seleccion_cooling_LimiteMaximo(void)
{
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    procesar_seleccion_cooling();
}

void test_mostrar_menu_region_Inicializacion(void)
{
    api_lcd_limpiar_Expect();
    api_lcd_posicion_cursor_Expect(0, 0);
    api_lcd_escribir_texto_Ignore();

    api_lcd_posicion_cursor_Expect(1, 1);
    api_lcd_posicion_cursor_Expect(1, 10);
    api_lcd_posicion_cursor_Expect(2, 1);
    api_lcd_posicion_cursor_Expect(2, 10);
    api_lcd_posicion_cursor_Expect(3, 1);
    api_lcd_escribir_texto_Ignore();

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    mostrar_menu_region();
}

void test_actualizar_cursor_region_LimpiezaDeEspacios(void)
{

    for (int f = 1; f <= 3; f++)
    {
        api_lcd_posicion_cursor_Expect(f, 0);
        api_lcd_enviar_dato_Expect(' ');
        api_lcd_posicion_cursor_Expect(f, 9);
        api_lcd_enviar_dato_Expect(' ');
    }

    api_lcd_posicion_cursor_Expect(1, 0x09);
    api_lcd_enviar_dato_Expect('>');

    actualizar_cursor_region();
}

void test_procesar_seleccion_region_BotonGuardaConfiguracion(void)
{
    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);

    api_confort_termico_poner_valor_region_Expect(1);
    api_lcd_limpiar_Expect();

    procesar_seleccion_region();
}

void test_procesar_seleccion_region_EncoderDerecha(void)
{
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    procesar_seleccion_region();
}

void test_mostrar_menu_escala_Inicializacion(void)
{
    api_lcd_limpiar_Expect();
    api_lcd_posicion_cursor_Expect(0, 0);
    api_lcd_escribir_texto_Ignore();

    api_lcd_posicion_cursor_Expect(1, 1);
    api_lcd_escribir_texto_Ignore();
    api_lcd_posicion_cursor_Expect(2, 1);
    api_lcd_escribir_texto_Ignore();

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    mostrar_menu_escala();
}

void test_actualizar_cursor_escala_PosicionCelsius(void)
{

    api_lcd_posicion_cursor_Expect(1, 0);
    api_lcd_enviar_dato_Expect('>');

    api_lcd_posicion_cursor_Expect(2, 0);
    api_lcd_enviar_dato_Expect(' ');

    actualizar_cursor_escala();
}

void test_actualizar_cursor_escala_PosicionFahrenheit(void)
{

    api_lcd_posicion_cursor_Expect(1, 0);
    api_lcd_enviar_dato_Expect(0x3E);

    api_lcd_posicion_cursor_Expect(2, 0);
    api_lcd_enviar_dato_Expect(0x20);

    actualizar_cursor_escala();
}

void test_procesar_seleccion_escala_BotonGuardaConfiguracion(void)
{
    api_debounce_leer_boton_ExpectAndReturn(PRESIONADO);

    api_lcd_limpiar_Expect();

    procesar_seleccion_escala();
}

void test_procesar_seleccion_escala_EncoderDerecha(void)
{
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(DER);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    procesar_seleccion_escala();
}

void test_procesar_seleccion_escala_EncoderIzquierda(void)
{
    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(IZQ);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    procesar_seleccion_escala();
}

void test_procesar_seleccion_escala_EncoderIzquierda_Limite(void)
{

    api_debounce_leer_boton_ExpectAndReturn(0);
    api_encoder_leer_ExpectAndReturn(IZQ);

    api_lcd_posicion_cursor_Ignore();
    api_lcd_enviar_dato_Ignore();

    procesar_seleccion_escala();
}

void menu_mef_reloj_ignores(void)
{
    api_lcd_fijar_linea_superior_Ignore();
    api_reloj_port_leer_calendario_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_debounce_leer_boton_IgnoreAndReturn(0);
    api_ds18b20_actualizar_mef_Ignore();
    api_reloj_port_temp_t temp = {25, 0};
    api_reloj_port_leer_temperatura_IgnoreAndReturn(temp);
    api_encoder_leer_IgnoreAndReturn(0);
    api_lcd_limpiar_Ignore();
    api_lcd_enviar_ascii_Ignore();
    api_lcd_posicion_cursor_Ignore();
}

// 1. PRESENTARTEMP
void test_mef_EntraCaso_PRESENTARTEMP(void)
{
    g_estado_reloj = PRESENTARTEMP;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 2. PRESENTARHORA
void test_mef_EntraCaso_PRESENTARHORA(void)
{
    g_estado_reloj = PRESENTARHORA;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 3. CONFIGURAR_DIA_ESP
void test_mef_EntraCaso_CONFIGURAR_DIA_ESP(void)
{
    g_estado_reloj = CONFIGURAR_DIA_ESP;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 4. CONFIGURAR_DIA_ENG
void test_mef_EntraCaso_CONFIGURAR_DIA_ENG(void)
{
    g_estado_reloj = CONFIGURAR_DIA_ENG;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 5. CONFIGURAR_MES_ESP
void test_mef_EntraCaso_CONFIGURAR_MES_ESP(void)
{
    g_estado_reloj = CONFIGURAR_MES_ESP;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 6. CONFIGURAR_MES_ENG
void test_mef_EntraCaso_CONFIGURAR_MES_ENG(void)
{
    g_estado_reloj = CONFIGURAR_MES_ENG;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 7. CONFIGURAR_ANIO
void test_mef_EntraCaso_CONFIGURAR_ANIO(void)
{
    g_estado_reloj = CONFIGURAR_ANIO;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 8. CONFIGURAR_HORA
void test_mef_EntraCaso_CONFIGURAR_HORA(void)
{
    g_estado_reloj = CONFIGURAR_HORA;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 9. CONFIGURAR_MIN
void test_mef_EntraCaso_CONFIGURAR_MIN(void)
{
    g_estado_reloj = CONFIGURAR_MIN;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 10. CONFIGURAR_SEG
void test_mef_EntraCaso_CONFIGURAR_SEG(void)
{
    g_estado_reloj = CONFIGURAR_SEG;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 11. CONFIGURAR_IDIOMA_INI
void test_mef_EntraCaso_CONFIGURAR_IDIOMA_INI(void)
{
    g_estado_reloj = CONFIGURAR_IDIOMA_INI;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 12. CONFIGURAR_IDIOMA
void test_mef_EntraCaso_CONFIGURAR_IDIOMA(void)
{
    g_estado_reloj = CONFIGURAR_IDIOMA;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 13. CONFIGURAR_MENU_INI
void test_mef_EntraCaso_CONFIGURAR_MENU_INI(void)
{
    g_estado_reloj = CONFIGURAR_MENU_INI;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 14. CONFIGURAR_SELECCION_MENU
void test_mef_EntraCaso_CONFIGURAR_SELECCION_MENU(void)
{
    g_estado_reloj = CONFIGURAR_SELECCION_MENU;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 15. MENU_COOLING_INI
void test_mef_EntraCaso_MENU_COOLING_INI(void)
{
    g_estado_reloj = MENU_COOLING_INI;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 16. SEL_COOLING
void test_mef_EntraCaso_SEL_COOLING(void)
{
    g_estado_reloj = SEL_COOLING;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 17. MENU_REGION_INI
void test_mef_EntraCaso_MENU_REGION_INI(void)
{
    g_estado_reloj = MENU_REGION_INI;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 18. SEL_REGION
void test_mef_EntraCaso_SEL_REGION(void)
{
    g_estado_reloj = SEL_REGION;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 19. MENU_ESCALA_INI
void test_mef_EntraCaso_MENU_ESCALA_INI(void)
{
    g_estado_reloj = MENU_ESCALA_INI;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

// 20. SEL_ESCALA
void test_mef_EntraCaso_SEL_ESCALA(void)
{
    g_estado_reloj = SEL_ESCALA;
    menu_mef_reloj_ignores();
    api_reloj_actualizar_mef(&reloj_test);
}

void test_mef_PRESENTARHORA(void)
{
    api_reloj_t reloj = {.seg = 1};

    api_reloj_port_leer_calendario_Expect(&reloj);

    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_escribir_texto_Ignore();

    api_debounce_leer_boton_IgnoreAndReturn(0);

    api_bme280_actualizar_datos_Ignore();
    api_bme280_presentar_temp_hum_Ignore();
    api_ds18b20_actualizar_mef_Ignore();

    api_reloj_inicializar();
    api_reloj_actualizar_mef(&reloj);
}

void test_mef_PRESENTARTEMP(void)
{
    api_reloj_t reloj = {.seg = 9};

    api_reloj_port_leer_calendario_Expect(&reloj);

    api_reloj_port_temp_t temp = {25, 0};
    api_reloj_port_leer_temperatura_ExpectAndReturn(temp);
    api_reloj_port_leer_temperatura_IgnoreAndReturn(temp);

    api_ds18b20_actualizar_mef_Ignore();
    api_lcd_enviar_bcd_Ignore();
    api_lcd_fijar_linea_superior_Ignore();
    api_lcd_fijar_linea_inferior_Ignore();
    api_lcd_enviar_ascii_Ignore();
    api_lcd_enviar_dato_Ignore();
    api_lcd_escribir_texto_Ignore();
    api_lcd_limpiar_Ignore();

    api_debounce_leer_boton_IgnoreAndReturn(0);

    test_g_estado_reloj = PRESENTARTEMP;

    api_reloj_actualizar_mef(&reloj);
}
