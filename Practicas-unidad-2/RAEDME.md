# ⚙️ Unidad 2 — Control ON-OFF con ADC, Teclado Matricial y Animatrónico con ESP32

![Microcontrolador](https://img.shields.io/badge/Microcontrolador-ESP32-blue)
![Control](https://img.shields.io/badge/Control-ON--OFF%20Hist%C3%A9resis-red)
![Perifericos](https://img.shields.io/badge/Perif%C3%A9ricos-LM35%20%7C%20Keypad%204x4%20%7C%20PIR%20%7C%20DFPlayer-blueviolet)
![Grupo](https://img.shields.io/badge/Grupo-IME%20702-orange)

Documentación de la **Unidad 2** de la asignatura de **Sistemas Embebidos**, integrada 
por las **Prácticas 5, 6 y 7**. En estas prácticas se aborda la adquisición analógica 
con el convertidor ADC de 12 bits del **ESP32** para control térmico ON-OFF con 
histéresis mediante el sensor **LM35** (incluyendo el ajuste con potenciómetros, el 
uso de un **keypad 4×4** con filtro de media móvil y la migración tras el daño del 
sensor digital DS18B20), así como el desarrollo de un **animatrónico interactivo** 
(inspirado en Foxy) con sensor **PIR**, **servomotor SG90**, **LED rojo** y 
reproducción de audio con **DFPlayer Mini**[cite: 271, 288, 306, 309].

---

## 📚 Prácticas Incluidas en la Unidad 2

| Práctica | Función / Enfoque Principal | Sensores y Entradas | Actuadores y Salidas |
| :--- | :--- | :--- | :--- |
| **Práctica 5** | Monitor de voltaje y temperatura con control ON-OFF e histéresis (`LL` y `HL` en `30°C–60°C`) | Sensor analógico **LM35** (`GPIO 34`) y 2 potenciómetros de `10 kΩ` (`GPIO 35` y `32`) | LCD `16x2` I2C (`0x27`) y 3 relevadores: foco (`120 V AC`), celda Peltier + disipador (`12 V DC`) y ventilador de circulación (`12 V DC`)[cite: 271] |
| **Práctica 6** | Controlador ON-OFF con entrada numérica por keypad, máquina de estados y filtro de media móvil (`N = 10`) | Sensor **LM35** (`GPIO 32`, reemplazo del DS18B20 averiado) y teclado matricial `4×4` | LCD `16x2` I2C (`0x27`) y 3 relevadores: foco calefactor, celda Peltier y ventilador de circulación[cite: 288] |
| **Práctica 7** | Animatrónico interactivo (Foxy) con estados de reposo, animación por `millis()` y tiempos aleatorios (`random()`) | Sensor de movimiento **PIR HC-SR501** (`GPIO 27`) | Servomotor **SG90** (`GPIO 18`, `20°` cerrada / `70°` abierta), **LED rojo** (`GPIO 4`, `220 Ω`) y **DFPlayer Mini** (`0001.mp3` y `0002.mp3`)[cite: 306] |

---

## 📌 Asignación de Pines del ESP32

### Práctica 5 — Control ON-OFF con Potenciómetros y LCD I2C

| Componente | Pin del ESP32 | Tipo / Bus | Función |
| :--- | :--- | :--- | :--- |
| **Sensor LM35 (`Vout`)** | `GPIO 34` | Entrada Analógica (`ADC1_CH6`) | Lectura proporcional a la temperatura (`10 mV/°C`) |
| **Potenciómetro `LL`** | `GPIO 35` | Entrada Analógica (`ADC1_CH7`) | Ajuste dinámico del umbral inferior (`30°C–60°C`) |
| **Potenciómetro `HL`** | `GPIO 32` | Entrada Analógica (`ADC1_CH4`) | Ajuste dinámico del umbral superior (`30°C–60°C`) |
| **LCD `16x2` I2C (`SDA` / `SCL`)** | `GPIO 21` / `GPIO 22` | Bus I2C (`0x27`) | Despliegue de `T`, porcentaje `P`, `LL` y `HL` |
| **Relevador Foco** | `GPIO 18` | Salida Digital | Conmuta el foco calefactor (`120 V AC`) |
| **Relevador Peltier** | `GPIO 19` | Salida Digital | Conmuta la celda Peltier y disipador (`12 V DC`) |
| **Relevador Circulación** | `GPIO 23` | Salida Digital | Mantiene activo el ventilador de circulación (`12 V DC`)[cite: 271] |

### Práctica 6 — Controlador ON-OFF con Keypad 4×4 y Filtro de Media Móvil

| Componente | Pin del ESP32 | Tipo / Bus | Función |
| :--- | :--- | :--- | :--- |
| **Sensor LM35 (`Vout`)** | `GPIO 32` | Entrada Analógica (`ADC1_CH4`, `ADC_11db`) | Lectura analógica filtrada (reemplaza al DS18B20) |
| **LCD `16x2` I2C (`SDA` / `SCL`)** | `GPIO 21` / `GPIO 22` | Bus I2C (`0x27`) | Muestra temperatura, porcentaje, umbrales y edición |
| **Keypad `4×4` (Filas 1 a 4)** | `GPIO 4`, `12`, `13`, `14` | Salidas Digitales (barrido) | Barrido secuencial de filas del teclado matricial |
| **Keypad `4×4` (Columnas 1 a 4)** | `GPIO 25`, `26`, `27`, `33` | Entradas Digitales (`INPUT_PULLUP`) | Lectura de columnas (`A`: editar `HL`, `B`: editar `LL`, `#`: confirmar, `*`: cancelar) |
| **Relevadores (Foco / Peltier / Circ.)** | `GPIO 18` / `19` / `23` | Salidas Digitales | Control de calefacción, enfriamiento y circulación[cite: 288] |

### Práctica 7 — Animatrónico con Sensor PIR, Servo SG90 y DFPlayer Mini

| Componente | Señal / Terminal | Pin del ESP32 | Función |
| :--- | :--- | :--- | :--- |
| **Sensor PIR HC-SR501** | `OUT` | `GPIO 27` | Detección digital de movimiento (requiere estabilización inicial) |
| **Servomotor SG90** | Señal PWM (`50 Hz`) | `GPIO 18` | Movimiento de mandíbula (`20°` cerrada, `70°` abierta cada `250 ms`) |
| **LED Rojo** | Ánodo (vía `220 Ω`) | `GPIO 4` | Ojo visible encendido durante la animación (`6000 ms`) |
| **DFPlayer Mini** | `TX` / `RX` del módulo | `GPIO 25` / `GPIO 26` | Comunicación UART (`Serial2` a `9600` baudios) para pistas `0001.mp3` y `0002.mp3`[cite: 306] |

---

## ⚠️ Seguridad Eléctrica y Buenas Prácticas

* **Aislamiento de carga AC y tierra común:** En las Prácticas 5 y 6, aísla 
  adecuadamente las conexiones de `120 V AC` del foco y los relés, y mantén una 
  referencia de tierra (`GND`) común entre el ESP32 y las fuentes de `DC` para 
  reducir el ruido en el ADC del LM35[cite: 271, 288].
* **Alimentación y tiempos de estabilización:** En la Práctica 7, asegúrate de 
  compartir `GND` si empleas alimentación externa para los actuadores, respeta 
  la espera de inicialización del DFPlayer Mini y del sensor PIR, y evita 
  obstrucciones mecánicas en el recorrido del servomotor[cite: 306].

---

## 👥 Autores y Créditos

* **Alejandro Almanza Perez** (Matrícula: `24033177`)
* **Vanessa Guadalupe Soria Zavala** (Matrícula: `24030215`)
* **Adán Rodriguez Ortiz** (Matrícula: `24033563`)
* *(Colaboración reportada en Práctica 7: America Aranzazu Rodriguez Perez, Matrícula `2403`)*[cite: 271, 288, 306]

**Institución:** Universidad Politécnica del Bicentenario (UPB) — Silao, Guanajuato  
**Asignatura:** Sistemas Embebidos (Grupo IME 702)  
**Docente:** Hugo Antonio Méndez Guzmán[cite: 271, 288, 306, 309]
