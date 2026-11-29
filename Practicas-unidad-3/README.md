# 🌡️ Unidad 3 — Control Térmico Proporcional, PID e Interfaz HMI con ESP32

![Microcontrolador](https://img.shields.io/badge/Microcontrolador-ESP32-blue)
![Control](https://img.shields.io/badge/Control-P%20%7C%20PID%20%2B%20Anti--Windup-red)
![HMI](https://img.shields.io/badge/HMI-LCD%20I2C%20%7C%20Nextion-blueviolet)
![Grupo](https://img.shields.io/badge/Grupo-IME%20702-orange)

Documentación de la **Unidad 3** de la asignatura de **Sistemas Embebidos**, que comprende 
las **Prácticas 8, 9 y 10 (Proyecto Final)**[cite: 199, 221, 243]. En estas prácticas se 
desarrolla un sistema de control térmico en lazo cerrado sobre **ESP32** utilizando el 
sensor analógico **LM35** y un **servomotor** acoplado mecánicamente a la perilla de un 
**dimmer** para regular el calentamiento generado por un foco dentro de una caja, 
evolucionando desde control proporcional (**P**) con teclado matricial y LCD I2C hasta 
control **PID** discreto con protección *anti-windup* y una interfaz gráfica **HMI Nextion** 
vía **UART (`Serial2`)**[cite: 199, 221, 243].

---

## 📚 Prácticas Incluidas en la Unidad 3

| Práctica | Estrategia de Control | Interfaz de Usuario y Visualización | Actuador y Carga Térmica |
| :--- | :--- | :--- | :--- |
| **Práctica 8** | Control proporcional ($\text{Salida} = K_p \times \text{Error}$, saturado `0–100%`) | Teclado matricial `4x4` (`A`: `SP`, `B`: `Kp`, `#`: confirmar, `*`: borrar) y LCD `16x2` I2C (`0x27`) | Servomotor (`5°–175°`) acoplado a dimmer y foco dentro de caja |
| **Práctica 9** | Control **PID** discreto ($T_s = 3.0\text{ s}$) con término derivativo sobre medición y *anti-windup* | Teclado matricial `4x4` (`A`: `SP`, `B`: `Kp`, `C`: `Ki`, `D`: `Kd`, `*`, `#`) y LCD `16x2` I2C (`0x27`) | Servomotor (`5°–175°`) acoplado a dimmer y foco dentro de caja |
| **Práctica 10 (Proyecto Final)** | Control **PID** discreto ($T_s = 3.0\text{ s}$) con *anti-windup* y límite integral (`-20` a `40`) | Pantalla táctil **Nextion** por `Serial2` (`9600` baudios), etiquetas (`tTemp`, `tSP`, `tErr`, `tOut`, `tMsg`) y gráfica (`ID 6`, 3 curvas) | Servomotor (`5°–175°`) acoplado a dimmer y foco de `100 W` en caja (sin celda Peltier)[cite: 199, 221, 243] |

---

## 📌 Asignación de Pines del ESP32

### Prácticas 8 y 9 (Keypad 4x4 + LCD 16x2 I2C)

| Componente | Pin / Terminal | Pin del ESP32 | Función |
| :--- | :--- | :--- | :--- |
| **Sensor LM35** | Salida analógica | `GPIO 35` | Lectura analógica de temperatura (`10 mV/°C`) |
| **Servomotor** | Señal PWM (`50 Hz`) | `GPIO 13` | Posición angular (`5°` a `175°`) acoplada al dimmer |
| **LCD 16x2 I2C** | `SDA` / `SCL` | `GPIO 27` / `GPIO 26` | Bus I2C (`0x27`) para `T`, `SP`, `E` y `OUT` (`%`) |
| **Teclado 4x4 (Filas)** | Filas 1 a 4 | `GPIO 19`, `18`, `5`, `4` | Barrido de filas del teclado matricial |
| **Teclado 4x4 (Columnas)** | Columnas 1 a 4 | `GPIO 32`, `33`, `25`, `14` | Lectura de columnas del teclado matricial[cite: 199, 221] |

### Práctica 10 — Proyecto Final (HMI Nextion por `Serial2`)

| Componente | Pin / Terminal | Pin del ESP32 | Función |
| :--- | :--- | :--- | :--- |
| **Sensor LM35** | Salida analógica | `GPIO 35` | Medición de temperatura interna (`10 mV/°C`, 7 muestras, offset `400 mV`) |
| **Servomotor** | Señal PWM (`50 Hz`) | `GPIO 13` | Ángulo (`5°` a `175°`) acoplado mecánicamente al dimmer |
| **Nextion HMI** | `RX` del ESP32 (`TX` pantalla) | `GPIO 27` | Recepción de comandos (`SP:`, `KP:`, `KI:`, `KD:`) por `Serial2` (`9600` baudios) |
| **Nextion HMI** | `TX` del ESP32 (`RX` pantalla) | `GPIO 26` | Envío de textos y gráfica (`ID 6`) terminados en `0xFF 0xFF 0xFF`[cite: 243] |

---

## ⚠️ Seguridad Eléctrica y Buenas Prácticas

* **Aislamiento de potencia AC:** Mantén físicamente separadas las conexiones 
  de baja tensión del ESP32 respecto al dimmer y al foco (incluyendo el foco de 
  `100 W` en la Práctica 10), con buen aislamiento y siempre sin energía al manipular.
* **Tierra común (`GND`) y calibración:** Comparte la referencia de tierra (`GND`) 
  entre el ESP32 y la fuente de alimentación de los actuadores (`6 V` y `0.75 A` 
  indicados en la Práctica 10), y verifica la orientación mecánica del servomotor 
  y el dimmer antes de operar[cite: 199, 221, 243].

---

## 👥 Autores y Créditos

* **Alejandro Almanza Perez** (Matrícula: `24033177`)
* **Vanessa Guadalupe Soria Zavala** (Matrícula: `24030215`)
* **Adán Rodriguez Ortiz** (Matrícula: `24033563`)

**Institución:** Universidad Politécnica del Bicentenario (UPB) — Silao, Guanajuato  
**Asignatura:** Sistemas Embebidos (Grupo IME 702)  
**Docente:** Hugo Antonio Méndez Guzmán[cite: 199, 221, 243]
