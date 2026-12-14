/*
  SEMV - Sistema Embebido de Monitoreo de Vibraciones
  Arduino UNO R3 (ATmega328P, 16 MHz). El reloj y el ADC los inicializa el nucleo Arduino.
  D2 boton de paro (INT0) | D3 LED verde | D4 LED rojo | D5 buzzer
  A1 sensor NTC | A4/A5 bus I2C (LCD 0x27 y MPU6050 0x68)
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

// ---------- Configuracion ----------
const uint8_t PIN_TEMP = A1, PIN_PARO = 2, PIN_VERDE = 3, PIN_ROJO = 4, PIN_BUZZER = 5;
const uint8_t MPU_DIR = 0x68;
const float LIMITE_VIB = 0.25;
const float LIMITE_TEMP = 40.0;
const float AJUSTE_TEMP = 0.0;
const float BETA = 3950.0;
const uint8_t TICKS_MUESTRA = 5;

LiquidCrystal_I2C lcd(0x27, 16, 2);

volatile bool paroActivado = false;
volatile uint8_t ticks = 0;

void isrParo() {
  paroActivado = true;
  PORTD &= ~(_BV(PD3));
  PORTD |= _BV(PD4);
}

ISR(TIMER1_COMPA_vect) {
  if (ticks < 255) ticks++;
}

void iniciarTimer1() {
  noInterrupts();
  TCCR1A = 0;
  TCCR1B = _BV(WGM12) | _BV(CS12) | _BV(CS10);
  TCNT1 = 0;
  OCR1A = 1561;
  TIMSK1 = _BV(OCIE1A);
  interrupts();
}

bool iniciarMPU() {
  Wire.beginTransmission(MPU_DIR);
  Wire.write(0x6B);
  Wire.write(0x00);
  return Wire.endTransmission() == 0;
}

bool leerVibracion(float &vibracion) {
  Wire.beginTransmission(MPU_DIR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU_DIR, (uint8_t)6) != 6) return false;

  float suma = 0;
  for (uint8_t eje = 0; eje < 3; eje++) {
    uint8_t alto = Wire.read();
    uint8_t bajo = Wire.read();
    float g = (int16_t)((alto << 8) | bajo) / 16384.0;
    suma += g * g;
  }
  vibracion = fabs(sqrt(suma) - 1.0);
  return true;
}

bool leerTemperatura(float &temperatura) {
  int lectura = analogRead(PIN_TEMP);
  if (lectura < 5 || lectura > 1018) return false;
  temperatura = 1.0 / (log(1.0 / (1023.0 / lectura - 1.0)) / BETA + 1.0 / 298.15)
                - 273.15 + AJUSTE_TEMP;
  return true;
}

void salidas(bool alarma, bool sonido) {
  digitalWrite(PIN_VERDE, alarma ? LOW : HIGH);
  digitalWrite(PIN_ROJO, alarma ? HIGH : LOW);
  if (sonido) tone(PIN_BUZZER, 1000);
  else noTone(PIN_BUZZER);
}

void linea(uint8_t fila, const char *texto) {
  char buffer[17];
  snprintf(buffer, sizeof(buffer), "%-16s", texto);
  lcd.setCursor(0, fila);
  lcd.print(buffer);
}

void mostrarParo() {
  salidas(true, false);
  linea(0, "PARO EMERGENCIA");
  linea(1, "Enviar R reset");
}

void atenderSerial() {
  while (Serial.available()) {
    char tecla = Serial.read();
    if ((tecla == 'R' || tecla == 'r') && digitalRead(PIN_PARO) == HIGH) paroActivado = false;
  }
}

void monitorear() {
  float vib = 0, temp = 0;
  bool okMpu = leerVibracion(vib);
  if (!okMpu) iniciarMPU();
  bool okTemp = leerTemperatura(temp);
  if (paroActivado) return;

  bool falla = !okMpu || !okTemp;
  bool alerta = falla || vib >= LIMITE_VIB || temp >= LIMITE_TEMP;
  salidas(alerta, alerta);

  char num[8], texto[17];
  if (okMpu) {
    dtostrf(vib, 4, 2, num);
    snprintf(texto, sizeof(texto), "Vib:%sg", num);
  } else strcpy(texto, "FALLA MPU6050");
  linea(0, texto);

  if (okTemp) {
    dtostrf(temp, 4, 1, num);
    snprintf(texto, sizeof(texto), "Temp:%s%cC", num, (char)223);
  } else strcpy(texto, "FALLA NTC");
  linea(1, texto);

  Serial.print(F("Vibracion: "));
  if (okMpu) Serial.print(vib, 2); else Serial.print(F("--"));
  Serial.print(F(" g | Temperatura: "));
  if (okTemp) Serial.print(temp, 1); else Serial.print(F("--"));
  Serial.print(F(" C | Estado: "));
  Serial.println(falla ? F("FALLA") : alerta ? F("ALERTA") : F("NORMAL"));
}

void setup() {
  pinMode(PIN_PARO, INPUT_PULLUP);
  pinMode(PIN_VERDE, OUTPUT);
  pinMode(PIN_ROJO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  Serial.begin(9600);

  Wire.begin();
  Wire.setWireTimeout(3000, true);
  iniciarMPU();
  lcd.init();
  lcd.backlight();
  linea(0, "Sistema SEMV");
  linea(1, "Iniciando...");
  delay(1000);

  attachInterrupt(digitalPinToInterrupt(PIN_PARO), isrParo, FALLING);
  if (digitalRead(PIN_PARO) == LOW) paroActivado = true;
  iniciarTimer1();
}

void loop() {
  static bool enParo = false;
  atenderSerial();

  if (paroActivado) {
    if (!enParo) mostrarParo();
    enParo = true;
    return;
  }
  if (enParo) {
    enParo = false;
    ticks = TICKS_MUESTRA;
  }
  if (ticks >= TICKS_MUESTRA) {
    ticks = 0;
    monitorear();
  }
}
