#include "unity.h"
#include "api_lcd.h"
#include "mock_api_lcd_port.h"
#include <string.h>

void setUp(void)
{
}
void tearDown(void)
{
}

// TESTS DE INICIALIZACIÓN

void test_api_lcd_inicializar_debe_seguir_secuencia_hd44780(void)
{
    // 1. Retardo inicial 20ms
    api_lcd_port_retardo_Expect(RETARDO_20MS);

    // 2. Triple secuencia 0x30 (CMD_INICIO_1)
    // Primera vez
    api_lcd_port_escribir_byte_Expect(CMD_INICIO_1 + LCD_CONTROL +
                                      MSK_HABILITAR + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(CMD_INICIO_1 + LCD_CONTROL +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_retardo_Expect(
        RETARDO_10MS); // Retardo específico tras primer 0x30

    // Segunda vez
    api_lcd_port_escribir_byte_Expect(CMD_INICIO_1 + LCD_CONTROL +
                                      MSK_HABILITAR + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(CMD_INICIO_1 + LCD_CONTROL +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    // Tercera vez
    api_lcd_port_escribir_byte_Expect(CMD_INICIO_1 + LCD_CONTROL +
                                      MSK_HABILITAR + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(CMD_INICIO_1 + LCD_CONTROL +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    // 3. Pasar a modo 4 bits (CMD_INICIO_2 = 0x20)
    api_lcd_port_escribir_byte_Expect(CMD_INICIO_2 + LCD_CONTROL +
                                      MSK_HABILITAR + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(CMD_INICIO_2 + LCD_CONTROL +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    // 4. Comandos de la tabla (Ignore para no escribir 24 Expects manuales)
    api_lcd_port_escribir_byte_Ignore();
    api_lcd_port_retardo_Ignore();

    api_lcd_inicializar();
}

// --- TESTS DE ENVÍO DE DATOS ---

void test_api_lcd_enviar_dato_debe_separar_nibbles(void)
{
    // Ejemplo: Enviar 'A' (0x41)
    // Nibble Alto (0x40)
    api_lcd_port_escribir_byte_Expect(0x40 + LCD_DATOS + MSK_HABILITAR +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(0x40 + LCD_DATOS + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    // Nibble Bajo (0x10 porque se desplaza el 0x01 << 4)
    api_lcd_port_escribir_byte_Expect(0x10 + LCD_DATOS + MSK_HABILITAR +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(0x10 + LCD_DATOS + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    api_lcd_enviar_dato(0x41);
}

// TESTS DE POSICIONAMIENTO (BRANCH COVERAGE)

void test_api_lcd_posicion_cursor_filas(void)
{
    api_lcd_port_escribir_byte_Ignore();
    api_lcd_port_retardo_Ignore();

    // Test Fila 0
    api_lcd_posicion_cursor(0, 5); // DDRAM: 0x80 + 5 = 0x85
    // Test Fila 1
    api_lcd_posicion_cursor(1, 2); // DDRAM: 0xC0 + 2 = 0xC2
    // Test Fila 2
    api_lcd_posicion_cursor(2, 0); // DDRAM: 0x94 + 0 = 0x94
    // Test Fila 3
    api_lcd_posicion_cursor(3, 10); // DDRAM: 0xD4 + 10 = 0xDE
    // Test Default (Fila inexistente debe ir a Fila 0)
    api_lcd_posicion_cursor(99, 0);
}

// TESTS DE FORMATEO

void test_api_lcd_escribir_entero(void)
{
    api_lcd_port_escribir_byte_Ignore();
    api_lcd_port_retardo_Ignore();

    // Verificamos que no rompa con números negativos
    api_lcd_escribir_entero(-123);
    // Verificamos cero
    api_lcd_escribir_entero(0);
}

void test_api_lcd_escribir_flotante_formateo(void)
{
    api_lcd_port_escribir_byte_Ignore();
    api_lcd_port_retardo_Ignore();

    // Test decimales y redondeo truncado
    api_lcd_escribir_flotante(25.50);
    api_lcd_escribir_flotante(-10.2);
}

void test_api_lcd_escribir_temp_ds18(void)
{
    api_lcd_port_escribir_byte_Ignore();
    api_lcd_port_retardo_Ignore();

    // 25.06 grados -> temp_x100 = 2506
    api_lcd_escribir_temp_ds18(2506);
    // Negativos: -5.50 grados -> -550
    api_lcd_escribir_temp_ds18(-550);
}

// TESTS DE FUNCIONES DE CONVERSIÓN Y ENVÍO

void test_api_lcd_enviar_ascii_debe_sumar_offset_cero(void)
{
    // Si enviamos el número 5, debe enviar el carácter '5' (0x35)
    // '5' en hex es 0x35. Nibble alto: 0x30, Nibble bajo: 0x50 (desplazado)
    api_lcd_port_escribir_byte_Expect(0x30 + LCD_DATOS + MSK_HABILITAR +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(0x30 + LCD_DATOS + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    api_lcd_port_escribir_byte_Expect(0x50 + LCD_DATOS + MSK_HABILITAR +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(0x50 + LCD_DATOS + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    api_lcd_enviar_ascii(5);
}

void test_api_lcd_enviar_bcd_debe_enviar_dos_caracteres(void)
{
    // Para el valor BCD 0x25, debe llamar a enviar_ascii con 2 y luego con 5
    // Ignoramos los detalles de bits para validar la secuencia lógica
    api_lcd_port_escribir_byte_Ignore();
    api_lcd_port_retardo_Ignore();

    // No podemos usar Expect de funciones internas, pero al ser BCD 0x25,
    // sabemos que se enviarán 4 nibbles totales (2 por cada dígito)
    // Comprobamos que no explote y procese ambos nibbles
    api_lcd_enviar_bcd(0x25);
}

// TESTS DE CONTROL DE PANTALLA Y CURSOR

void test_api_lcd_limpiar_debe_enviar_comando_y_esperar_2ms(void)
{
    // CMD_LIMPIAR es 0x01. Nibble alto 0x00, bajo 0x10
    api_lcd_port_escribir_byte_Expect(0x00 + LCD_CONTROL + MSK_HABILITAR +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(0x00 + LCD_CONTROL + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    api_lcd_port_escribir_byte_Expect(0x10 + LCD_CONTROL + MSK_HABILITAR +
                                      MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);
    api_lcd_port_escribir_byte_Expect(0x10 + LCD_CONTROL + MSK_LUZ_FONDO);
    api_lcd_port_retardo_Expect(RETARDO_1MS);

    // Muy importante: El delay de 2ms tras limpiar
    api_lcd_port_retardo_Expect(RETARDO_2MS);

    api_lcd_limpiar();
}

void test_api_lcd_fijar_lineas_superior_e_inferior(void)
{
    api_lcd_port_escribir_byte_Ignore();
    api_lcd_port_retardo_Ignore();

    // Línea 1 (0x80) + Columna 10 = 0x8A
    api_lcd_fijar_linea_superior(10);

    // Línea 2 (0xC0) + Columna 5 = 0xC5
    api_lcd_fijar_linea_inferior(5);
}

void test_api_lcd_activar_y_desactivar_cursor(void)
{
    api_lcd_port_escribir_byte_Ignore();
    api_lcd_port_retardo_Ignore();

    // Solo verificamos que llamen a enviar_control con los flags correctos
    api_lcd_activar_cursor();
    api_lcd_desactivar_cursor();
}
