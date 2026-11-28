# 📘 Sistemas Embebidos — Repositorio General de Prácticas (ESP32)

![Microcontrolador](https://img.shields.io/badge/Microcontrolador-ESP32-blue)
![Framework](https://img.shields.io/badge/Framework-Arduino%20IDE-00979D)
![Simulación](https://img.shields.io/badge/Simulación-Wokwi%20%26%20LabVIEW-purple)
![Asignatura](https://img.shields.io/badge/Asignatura-Sistemas%20Embebidos-green)
![Grupo](https://img.shields.io/badge/Grupo-IME%20702-orange)

Repositorio general de la asignatura de **Sistemas Embebidos** en la 
**Universidad Politécnica del Bicentenario (UPB)**. Reúne las prácticas de la 
**Unidad 1**, la **Unidad 2** y las etapas de cierre/proyecto final (**Prácticas 9 y 10**), 
desarrolladas con el microcontrolador **ESP32** e integrando entradas/salidas 
digitales, conmutación de potencia, adquisición analógica (ADC), control ON-OFF 
con histéresis, control proporcional (P), control **PID** con protección *anti-windup*, 
buses **I2C** y **1-Wire**, teclados matriciales, servomotores, audio, interfaz 
HMI **Nextion** vía **UART (`Serial2`)** y pruebas en simulación y hardware físico[cite: 1, 2, 20, 22, 23, 25, 38, 40, 56, 58, 75, 77, 94, 150, 152, 155, 173, 176, 181, 183, 185, 189].

---

## 📁 Estructura General del Repositorio

* **`Unidad 1` (Prácticas 1 a 4):** Fundamentos de E/S digitales (`INPUT_PULLUP`), 
  conmutación con transistor NPN y diodo *flyback*, control de cargas AC mediante 
  relevador, monitoreo y control ON-OFF de nivel con sensor ultrasónico **HC-SR04**, 
  y control térmico ON-OFF con histéresis usando **DS18B20** y **LCD 16x2 I2C**[cite: 95, 101, 102, 107, 108, 113, 114, 123, 128, 129, 150, 155, 156].
* **`Practicas-unidad-2` (Prácticas 5 a 8):** Evolución hacia control ON-OFF con 
  histéresis usando **LM35** y potenciómetros (**Práctica 5**), teclado matricial 4x4 
  y filtro de media móvil (**Práctica 6**), sistema interactivo con sensor PIR, 
  servomotor SG90 y reproductor DFPlayer (**Práctica 7**), y control proporcional (P) 
  de temperatura con servomotor acoplado a dimmer (**Práctica 8**)[cite: 22, 25, 38, 40, 56, 58, 75, 77, 81].
* **`Práctica 9`:** Control **PID** discreto de temperatura con sensor **LM35**, 
  servomotor acoplado a **dimmer**, **teclado matricial 4x4** para ajustar `SP`, `Kp`, 
  `Ki` y `Kd`, y **LCD 16x2 I2C**[cite: 155, 158, 159, 160, 167, 168].
* **`Práctica 10` (Proyecto Final):** Control **PID** de temperatura con **LM35**, 
  servomotor acoplado a **dimmer** sobre **foco de 100 W**, e **interfaz HMI Nextion** 
  por **`Serial2`** (`GPIO 27`/`26`) con ajuste de parámetros y gráfica de variables[cite: 176, 181, 182, 183, 193].

---

## 🛠️ Mapa General de Prácticas

| Práctica / Etapa | Tema / Enfoque | Sensores / Entradas | Actuadores / Salidas Clave |
| :--- | :--- | :--- | :--- |
| **Práctica 1 (U1)** | E/S digital, transistor y relé AC | Pulsadores (`GPIO 21`, `19`) | LED (`GPIO 2`), Motor DC + 2N2222, Relé + Foco AC[cite: 101, 102, 107, 108, 113, 114] |
| **Práctica 2 (U1)** | Control ON-OFF de nivel con mediana | HC-SR04 (`13, 14`) + 3 botones (`18, 32, 19`) | 2 Relés (`GPIO 4, 5`) + LCD I2C (`26, 27`)[cite: 123, 128, 129, 130, 142] |
| **Práctica 3 (U1)** | Control ON-OFF térmico e histéresis | DS18B20 (`4`) + 3 botones (`12, 13, 14`) | 3 Relés (`GPIO 18, 19, 23`) + LCD I2C (`21, 22`)[cite: 150, 154, 155, 156] |
| **Práctica 4 (U1)** | Integración de señales y control (U1) | Entradas digitales/analógicas | Indicadores y actuadores de control |
| **Práctica 5 (U2)** | Control ON-OFF con histéresis y ADC | LM35 (`34`) + 2 potenciómetros (`35, 32`) | 3 Relés (`GPIO 18, 19, 23`) + LCD I2C (`21, 22`)[cite: 2, 22, 25, 26] |
| **Práctica 6 (U2)** | Teclado 4x4 y filtro media móvil | LM35 (`32`) + Keypad 4x4 (`4,12,13,14` / `25,26,27,33`) | 3 Relés (`GPIO 18, 19, 23`) + LCD I2C (`21, 22`)[cite: 38, 40, 41, 42, 43] |
| **Práctica 7 (U2)** | Animatrónico y temporización `millis()` | Sensor PIR HC-SR501 (`GPIO 27`) | Servo SG90 (`18`), LED (`4`), DFPlayer (`25, 26`)[cite: 58, 59, 60, 65] |
| **Práctica 8 (U2)** | Control proporcional ($\text{Salida} = K_p \cdot e$) | LM35 (`35`) + Keypad 4x4 (`19,18,5,4` / `32,33,25,14`) | Servo + Dimmer (`13`) + LCD I2C (`27, 26`)[cite: 77, 78, 79, 80] |
| **Práctica 9** | Control PID discreto + Keypad + LCD | LM35 (`35`) + Keypad 4x4 (`19,18,5,4` / `32,33,25,14`) | Servo (`13`) + Dimmer + LCD I2C (`27, 26`)[cite: 159, 160, 163, 164, 168] |
| **Práctica 10 (Final)** | Control PID + HMI Nextion (`Serial2`) | LM35 (`35`) + Pantalla táctil Nextion (`RX 27, TX 26`) | Servo (`13`) + Dimmer + Foco 100 W + HMI Nextion[cite: 176, 182, 183, 185] |

---

## ⚠️ Seguridad Eléctrica y Buenas Prácticas

* **Separación de potencia y control:** Aísla físicamente las etapas de corriente 
  alterna (110–127 V AC / 120 V AC) y cargas de mayor potencia (como focos o dimmers) 
  respecto a los pines del ESP32, manipulando conexiones AC siempre sin energía.
* **Tierra común (`GND`):** Unifica la referencia `GND` entre el ESP32 y las 
  fuentes externas de motores, bombas, celdas Peltier, servomotores, módulos de 
  audio o etapas de control cuando corresponda.
* **Disipación y verificación previa:** Emplea disipador en celdas Peltier, diodo 
  *flyback* en cargas inductivas DC y revisa *pinout*, lógica de relés y acoplamientos 
  mecánicos antes de energizar[cite: 8, 9, 27, 61, 82, 83, 108, 114, 119, 131, 144, 154, 155, 157, 158, 162, 180, 182, 185].

---

## 👥 Autores y Créditos

* **Alejandro Almanza Perez** (Matrícula: `24033177`)
* **Vanessa Guadalupe Soria Zavala** (Matrícula: `24030215`)
* **Adán Rodriguez Ortiz** (Matrícula: `24033563`)

**Institución:** Universidad Politécnica del Bicentenario (UPB) — Silao, Guanajuato  
**Asignatura:** Sistemas Embebidos (Grupo IME 702)  
**Docente:** Hugo Antonio Méndez Guzmán[cite: 152, 153, 173, 174]
