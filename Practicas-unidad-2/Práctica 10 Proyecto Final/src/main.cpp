#include <Arduino.h>
#include <ESP32Servo.h>

// -------- SENSOR LM35 --------
const int pinLM35 = 35;

// -------- SERVOMOTOR (Pin 13) --------
const uint8_t SERVO_PIN = 13;
Servo miServomotor;
const int ANG_MIN = 5;
const int ANG_MAX = 175;

// -------- NEXTION HMI (Serial2 en Pines RX: 27, TX: 26) --------
const int NEXTION_BAUD = 9600;

// -------- GRÁFICA NEXTION (ID: 6) --------
const int H_GRAF = 155;
const float TEMP_MIN_GRAF = 20.0;
const float TEMP_MAX_GRAF = 40.0;
const float ERR_RANGO_GRAF = 5.0;

// -------- VARIABLES DE PROCESO Y PID --------
float tempReal = 0.0;
float tempAnterior = 0.0;
float setpoint = 0.0;
float error = 0.0;
float errorAnterior = 0.0;

// Constantes PID
float Kp = 0.0;
float Ki = 0.0;
float Kd = 0.0;

// Términos del PID discreto
float P = 0.0;
float I = 0.0;
float D = 0.0;
float salidaP = 0.0;
float salidaSinSaturar = 0.0;
const float Ts = 3.0;

// Buffer de bytes crudos desde Serial2
uint8_t rawBuf[64];
int rawLen = 0;

// -------- ENVÍO DE COMANDOS A NEXTION --------
void enviarANextion(const String& comando) {
  Serial2.print(comando);
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial2.write(0xFF);
}

// -------- ACTUALIZAR ETIQUETAS --------
void actualizarTextosNextion() {
  enviarANextion("tTemp.txt=\"" + String(tempReal, 1) + "\"");
  enviarANextion("tSP.txt=\"" + String(setpoint, 1) + "\"");
  enviarANextion("tErr.txt=\"" + String(error, 1) + "\"");
  enviarANextion("tOut.txt=\"" + String((int)salidaP) + "\"");
  enviarANextion("tMsg.txt=\"Sistema OK\"");
}

// -------- ACTUALIZAR TEXTOS Y GRÁFICA --------
void actualizarNextion() {
  actualizarTextosNextion();

  float spanTemp = TEMP_MAX_GRAF - TEMP_MIN_GRAF;
  if (spanTemp <= 0.0) spanTemp = 20.0;

  int yTemp = constrain(
    (int)(((tempReal - TEMP_MIN_GRAF) / spanTemp) * H_GRAF),
    0, H_GRAF
  );
  int ySP = constrain(
    (int)(((setpoint - TEMP_MIN_GRAF) / spanTemp) * H_GRAF),
    0, H_GRAF
  );
  int yErr = constrain(
    (int)((H_GRAF / 2.0) +
    ((error / ERR_RANGO_GRAF) * (H_GRAF / 2.0))),
    0, H_GRAF
  );

  enviarANextion("add 6,0," + String(yTemp));
  enviarANextion("add 6,1," + String(ySP));
  enviarANextion("add 6,2," + String(yErr));
}

// -------- LECTURA DEL LM35 --------
float leerLM35Promedio() {
  long sumaMv = 0;
  int numMuestras = 7;
  for (int i = 0; i < numMuestras; i++) {
    sumaMv += analogReadMilliVolts(pinLM35);
    delay(10);
  }
  float promedioMv = sumaMv / (float)numMuestras;

  float offsetMv = 400.0;
  float mvReales = promedioMv - offsetMv;
  if (mvReales < 0.0) mvReales = 0.0;

  return mvReales / 10.0;
}

// -------- EXTRAER VALOR NUMÉRICO --------
bool extraerValorParametro(
  const uint8_t* buf,
  int len,
  int inicioDatos,
  float& outVal
) {
  int resto = len - inicioDatos;
  if (resto <= 0) return false;

  if (resto >= 4) {
    uint32_t valBin =
      (uint32_t)buf[inicioDatos] |
      ((uint32_t)buf[inicioDatos + 1] << 8) |
      ((uint32_t)buf[inicioDatos + 2] << 16) |
      ((uint32_t)buf[inicioDatos + 3] << 24);
    outVal = (float)valBin;
    return true;
  }

  String txt = "";
  for (int k = inicioDatos; k < len; k++) {
    if ((buf[k] >= '0' && buf[k] <= '9') || buf[k] == '.') {
      txt += (char)buf[k];
    }
  }
  txt.trim();
  if (txt.length() == 0) return false;

  outVal = txt.toFloat();
  return true;
}

// -------- PROCESAR TRAMA RAW RECIBIDA DE NEXTION --------
void procesarTramaRaw(const uint8_t* buf, int len) {
  for (int i = 0; i <= len - 3; i++) {
    // SP
    if (buf[i] == 'S' && buf[i + 1] == 'P' && buf[i + 2] == ':') {
      float nuevoSP = 0.0;
      if (extraerValorParametro(buf, len, i + 3, nuevoSP)
          && nuevoSP > 0.0) {
        setpoint = nuevoSP;
        error = setpoint - tempReal;
        Serial.print("Nuevo SP aplicado: ");
        Serial.println(setpoint, 1);
        actualizarTextosNextion();
      } else {
        Serial.println("SP ignorado (0 o vacío)");
      }
      return;
    }

    // KP
    if (buf[i] == 'K' && buf[i + 1] == 'P' && buf[i + 2] == ':') {
      float valKp = 0.0;
      if (extraerValorParametro(buf, len, i + 3, valKp)) {
        Kp = valKp;
        Serial.print("Nuevo Kp aplicado: ");
        Serial.println(Kp, 1);
      }
      return;
    }

    // KI
    if (buf[i] == 'K' && buf[i + 1] == 'I' && buf[i + 2] == ':') {
      float valKi = 0.0;
      if (extraerValorParametro(buf, len, i + 3, valKi)) {
        Ki = valKi / 10.0;
        Serial.print("Nuevo Ki aplicado: ");
        Serial.println(Ki, 2);
      }
      return;
    }

    // KD
    if (buf[i] == 'K' && buf[i + 1] == 'D' && buf[i + 2] == ':') {
      float valKd = 0.0;
      if (extraerValorParametro(buf, len, i + 3, valKd)) {
        Kd = valKd / 10.0;
        Serial.print("Nuevo Kd aplicado: ");
        Serial.println(Kd, 2);
      }
      return;
    }
  }
}

// -------- CONFIGURACIÓN --------
void setup() {
  Serial.begin(115200);
  Serial2.begin(NEXTION_BAUD, SERIAL_8N1, 27, 26);

  analogSetAttenuation(ADC_2_5db);

  miServomotor.setPeriodHertz(50);
  miServomotor.attach(SERVO_PIN, 500, 2400);
  miServomotor.write(ANG_MIN);

  delay(1500);

  tempReal = leerLM35Promedio();
  tempAnterior = tempReal;
  error = setpoint - tempReal;

  Serial.println("=== SISTEMA PID HMI NEXTION (ID: 6) INICIADO ===");
  actualizarNextion();
}

// -------- PROGRAMA PRINCIPAL --------
void loop() {
  // 1. Leer comandos enviados por Nextion
  while (Serial2.available() > 0) {
    uint8_t b = Serial2.read();
    if (b == 0xFF) {
      if (rawLen > 0) {
        procesarTramaRaw(rawBuf, rawLen);
        rawLen = 0;
      }
    } else {
      if (rawLen < (int)sizeof(rawBuf) - 1) {
        rawBuf[rawLen++] = b;
      }
    }
  }

  // 2. Ejecución del PID discreto cada 3 segundos
  static unsigned long ultimoMuestreo = 0;
  unsigned long ahora = millis();
  if (ahora - ultimoMuestreo >= (unsigned long)(Ts * 1000.0)) {
    ultimoMuestreo = ahora;

    tempAnterior = tempReal;
    tempReal = leerLM35Promedio();
    errorAnterior = error;
    error = setpoint - tempReal;

    // Acción proporcional
    P = Kp * error;

    // Acción integral con anti-windup
    bool saturadoArriba = (salidaP >= 100.0 && error > 0.0);
    bool saturadoAbajo = (salidaP <= 0.0 && error < 0.0);
    if (!saturadoArriba && !saturadoAbajo) {
      I = I + (Ki * error * Ts);
      I = constrain(I, -20.0, 40.0);
    }

    // Acción derivativa sobre la variable medida
    D = -Kd * (tempReal - tempAnterior) / Ts;

    // Salida del controlador PID
    salidaSinSaturar = P + I + D;
    salidaP = constrain(salidaSinSaturar, 0.0, 100.0);

    // Mapeo al servomotor
    int anguloServo = map(
      (int)(salidaP * 10.0),
      0, 1000,
      ANG_MIN, ANG_MAX
    );
    miServomotor.write(anguloServo);

    // Monitor Serie
    Serial.print("[PID Nextion] SP: ");
    Serial.print(setpoint, 1);
    Serial.print(" | T: ");
    Serial.print(tempReal, 1);
    Serial.print(" | Err: ");
    Serial.print(error, 1);
    Serial.print(" | P: ");
    Serial.print(P, 1);
    Serial.print(" | I: ");
    Serial.print(I, 1);
    Serial.print(" | D: ");
    Serial.print(D, 1);
    Serial.print(" | OUT: ");
    Serial.print(salidaP, 1);
    Serial.print("% | Ángulo: ");
    Serial.println(anguloServo);

    actualizarNextion();
  }
}
