# Especificación de requisitos

Documento con la especificación de requisitos del firmware


| REV | YYYY.MM.DD | Autor           | Descripción de los cambios           |
|-----|------------|-----------------|--------------------------------------|
|   1 | 2025.11.14 | Jorge Vásquez   | Versión inicial del archivo          |
|   2 | 2026.03.30 | Jorge Vásquez   | Actualización matriz de trazabilidad |

## Introducción

### Propósito

Este documento representa la especificación de requerimientos de un dispositivo diseñado para monitorear parámetros ambientales en espacios interiores. Gracias a un modelo de IA, tiene la capacidad de indicar la temperatura de confort ideal, lo que permite determinar con precisión el ajuste óptimo de los sistemas de aire acondicionado. Está dirigido a los desarrolladores que se ocupan del análisis, diseño e implementación, así como también a quienes desarrollen las pruebas del software.

### Ámbito del sistema

El dispositivo llevará el nombre comercial de sistema inteligente de monitoreo ambiental(SIMA), y se comercializará como un equipo autónomo destinado a oficinas y apartamentos en edificios.

### Referencias

- Plan de trabajo.

### Funciones del producto

El firmware aquí especificado brindará las siguientes funcionalidades:

1. Medir temperatura y humedad de un espacio interior en tiempo real utilizando el sensor BME280.
2. Medir la temperatura externa de la habitación en tiempo real utilizando el sensor DS18B20.
3. Mostrar la fecha y hora en tiempo real utilizando el módulo DS3231.
4. Capacidad de desplegar un modelo de IA que puede ejecutar un modelo de confort térmico adaptativo.
5. Realizar la predicción de la temperatura neutral en la que debe estar la habitación utilizando el modelo de IA desarrollado.
6. Gestionar la información que se muestra en la pantalla LCD 20x4, así como los diferentes menús de configuración.
7. Capacidad para detectar el uso de un encoder rotatorio para el manejo de las interfaces de usuario en la pantalla LCD.

### Características de los usuarios

Los usuarios finales de este producto son personas que trabajan desde casa o en oficinas y no necesitan ningún tipo de formación previa para utilizar este dispositivo.

## Requisitos Específicos

### Requisitos de usuario

**Requerimientos funcionales:**
- **SIMA-R001**: El sistema debe adquirir datos de los sensores de temperatura y humedad.
- **SIMA-R002**: El sistema debe mostrar en pantalla los datos actuales de temperatura y humedad.
- **SIMA-R003**: El sistema debe permitir cambiar la escala de temperatura entre grados Celsius y Fahrenheit.
- **SIMA-R004**: El sistema debe mostrar la fecha y hora actual.
- **SIMA-R005**: El sistema debe determinar la temperatura de confort de la habitación.
- **SIMA-R006**: El sistema debe permitir al usuario controlar sus funciones principales mediante un encoder rotatorio.

**Requerimientos de documentación:**
- **SIMA-R007**: Toda la documentación del proyecto se almacenará bajo un sistema de control de versiones GIT.

**Requerimientos de hardware:**
- **SIMA-R008**: El dispositivo debe usar una batería de litio recargable.
- **SIMA-R009**: El dispositivo debe incorporar un sensor de temperatura y humedad.
- **SIMA-R010**: El dispositivo debe incorporar una pantalla.

**Requerimientos de testing:**
- **SIMA-R011**: Pruebas unitarias de cada función de software.
- **SIMA-R012**: Pruebas de integración.
- **SIMA-R013**: Pruebas de sistema.
- **SIMA-R014**: Pruebas de aceptación.

### Matriz de Trazabilidad de Requisitos (MTR)


| ID Requisito | Descripción del Requisito | Componente / Módulo | Pruebas Unitarias (PU) | Pruebas Integración (PI) | Pruebas Sistema (PS) |
| :--- | :--- | :--- | :---: | :---: | :---: |
| **SIMA-R001** | Adquisición de los datos de temperatura y humedad | Driver / api_bme280.c y api_ds18b20.c | ✅ Pasó | ✅ Pasó | ✅ Pasó |
| **SIMA-R002** | Mostrar datos en LCD | Driver / api_lcd.c | ✅ Pasó | ✅ Pasó | ✅ Pasó |
| **SIMA-R003** | Cambio Celsius/Fahrenheit | Lógica de conversión / api_bme280.c y api_ds18b20.c | ✅ Pasó | ✅ Pasó | ✅ Pasó |
| **SIMA-R004** | Mostrar fecha y hora actual | Driver / api_reloj.c | ✅ Pasó | ✅ Pasó | ✅ Pasó |
| **SIMA-R005** | Determinar confort térmico | Modelo IA inferencia / api_confort_termico.c | ✅ Pasó | ✅ Pasó | ✅ Pasó |
| **SIMA-R006** | Control mediante encoder | Driver / api_encoder.c | ✅ Pasó | ✅ Pasó | ✅ Pasó |
| **SIMA-R007** | Almacenamiento en GIT | Repositorio en Github | N/A | N/A | ✅ Pasó |
| **SIMA-R008** | Uso de batería de litio | Hardware / modulo de carga de bateria 18650 | N/A | ✅ Pasó | ✅ Pasó |
| **SIMA-R009** | Incorporar sensores de temperatura y humedad | Hardware / sensor bme280 y ds18b20 | N/A | ✅ Pasó | ✅ Pasó |
| **SIMA-R010** | Incorporar pantalla | Hardware / pantalla LCD 20x4 | N/A | ✅ Pasó | ✅ Pasó |
| **SIMA-R011** | Pruebas unitarias | Software general | ✅ Pasó | N/A | N/A |
| **SIMA-R012** | Pruebas de integración | Software general | N/A | ✅ Pasó | N/A |
| **SIMA-R013** | Pruebas de sistema | SIMA | N/A | N/A | ✅ Pasó |
| **SIMA-R014** | Pruebas de aceptacion | Requisitos de usuario | ✅ Pasó | ✅ Pasó | ✅ Pasó |

**Leyenda:**
- **✅ Pasó:** Prueba ejecutada con éxito.
- **⏳ Pendiente:** Prueba planificada pero no ejecutada.
- **N/A:** No aplica para este nivel de prueba.
