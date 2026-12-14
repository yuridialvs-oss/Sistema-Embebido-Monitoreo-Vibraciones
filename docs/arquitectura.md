# Documentación técnica — SEMV

## 1. Descripción
El Sistema Embebido de Monitoreo de Vibraciones (SEMV) es una prueba de concepto académica basada en Arduino UNO R3. Integra adquisición de vibración y temperatura, visualización local y señalización de condiciones de alerta.

## 2. Interfaces de hardware
| Elemento | Interfaz / conexión |
|---|---|
| MPU6050 | I2C, dirección 0x68 |
| LCD 16x2 I2C | I2C, dirección 0x27 |
| Termistor NTC | Entrada analógica A1 |
| Botón de paro | D2, interrupción externa INT0, INPUT_PULLUP |
| LED verde | D3 |
| LED rojo | D4 |
| Buzzer | D5 |
| Bus I2C | SDA A4, SCL A5 |

Todos los módulos comparten GND. Verificar tensión lógica, orientación, resistencias y alimentación antes de conectar hardware real.

## 3. Lógica de operación
1. Inicialización de GPIO, puerto serial, bus I2C, LCD y sensor MPU6050.
2. Configuración de una base de tiempo con Timer1.
3. Muestreo periódico de aceleración y temperatura.
4. Cálculo de una magnitud de vibración como desviación de la aceleración total respecto de 1 g.
5. Cálculo de temperatura del NTC mediante ecuación Beta.
6. Visualización de datos y activación de indicadores cuando hay umbral excedido o falla de lectura.
7. El botón activa el estado de paro de emergencia; la liberación se solicita mediante comando serial R cuando el botón ya está liberado.

## 4. Pruebas documentadas
La simulación en Wokwi se utilizó para observar el comportamiento en estado normal, alerta de temperatura, alerta de vibración y paro de emergencia. Las capturas de simulación deben mantenerse como evidencia de pruebas virtuales, no como evidencia de ensamble físico.

## 5. Alcance y limitaciones
- No se ha declarado un prototipo físico construido.
- La magnitud de vibración implementada es didáctica; no equivale a RMS ni sustituye un analizador de vibraciones calibrado.
- Los umbrales de temperatura y vibración requieren calibración y validación para cada aplicación.
- El diseño de PCB es una propuesta de distribución/ruteo y no debe considerarse liberado para fabricación sin revisión eléctrica, DRC y validación de manufacturabilidad.

## 6. Estructura del repositorio
- `firmware/SEMV.ino`: firmware Arduino.
- `docs/arquitectura.md`: esta documentación técnica.
- `README.md`: introducción, objetivo, hardware y alcance.
