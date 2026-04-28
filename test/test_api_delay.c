#include "unity.h"
#include "api_delay.h"
#include "mock_api_delay_port.h"

static api_delay_t mi_delay;

void setUp(void)
{
    // Limpiamos la estructura antes de cada test
    api_delay_inicializar(&mi_delay, 100);
}

void tearDown(void)
{
}

// TESTS DE INICIALIZACIÓN

void test_inicializar_debe_configurar_duracion_y_estado(void)
{
    api_delay_t delay_test;
    api_delay_inicializar(&delay_test, 500);

    TEST_ASSERT_EQUAL_UINT32(500, delay_test.duracion);
    TEST_ASSERT_FALSE(delay_test.esta_corriendo);
}

// TESTS DE LÓGICA DE TIEMPO

void test_leer_primera_vez_debe_iniciar_el_delay(void)
{
    // Al llamar por primera vez, debe obtener el tiempo actual
    api_delay_port_obtener_tiempo_ExpectAndReturn(1000);

    bool resultado = api_delay_leer(&mi_delay);

    TEST_ASSERT_FALSE(resultado); // Apenas inicia, no puede haber expirado
    TEST_ASSERT_TRUE(mi_delay.esta_corriendo);
    TEST_ASSERT_EQUAL_UINT32(1000, mi_delay.tiempo_inicio);
}

void test_leer_mientras_corre_no_expirado(void)
{
    // 1. Iniciamos el delay en t=1000 con duración 100
    api_delay_port_obtener_tiempo_ExpectAndReturn(1000);
    api_delay_leer(&mi_delay);

    // 2. Simulamos lectura en t=1050 (faltan 50ms)
    api_delay_port_obtener_tiempo_ExpectAndReturn(1050);

    bool resultado = api_delay_leer(&mi_delay);

    TEST_ASSERT_FALSE(resultado);
    TEST_ASSERT_TRUE(mi_delay.esta_corriendo); // Sigue corriendo
}

void test_leer_cuando_expira_exactamente(void)
{
    // 1. Inicia en t=1000 (duración 100)
    api_delay_port_obtener_tiempo_ExpectAndReturn(1000);
    api_delay_leer(&mi_delay);

    // 2. Exactamente en t=1100 (1000 + 100)
    api_delay_port_obtener_tiempo_ExpectAndReturn(1100);

    bool resultado = api_delay_leer(&mi_delay);

    TEST_ASSERT_TRUE(resultado);
    TEST_ASSERT_FALSE(mi_delay.esta_corriendo); // Se detiene al expirar
}

void test_leer_maneja_overflow_del_tick(void)
{
    // 1. Configuramos un delay de 100ms
    api_delay_inicializar(&mi_delay, 100);

    // Iniciamos cerca del límite (faltan 16ms para el overflow)
    api_delay_port_obtener_tiempo_ExpectAndReturn(0xFFFFFFF0);
    api_delay_leer(&mi_delay);

    // 2. Simulamos que el tiempo avanza 110ms totales:
    // 16ms para llegar a 0 + 94ms adicionales = 110ms.
    // El tick actual será 94 (0x5E)
    api_delay_port_obtener_tiempo_ExpectAndReturn(0x0000005E);

    bool resultado = api_delay_leer(&mi_delay);

    // Ahora (0x5E - 0xFFFFFFF0) es 110. 110 >= 100 es TRUE.
    TEST_ASSERT_TRUE(resultado);
    TEST_ASSERT_FALSE(mi_delay.esta_corriendo);
}

// TESTS DE ESCRITURA

void test_escribir_debe_cambiar_duracion_sin_afectar_estado(void)
{
    api_delay_port_obtener_tiempo_ExpectAndReturn(1000);
    api_delay_leer(&mi_delay);

    api_delay_escribir(&mi_delay, 1000);

    TEST_ASSERT_EQUAL_UINT32(1000, mi_delay.duracion);
    TEST_ASSERT_TRUE(mi_delay.esta_corriendo); // No debe detener el delay
}
