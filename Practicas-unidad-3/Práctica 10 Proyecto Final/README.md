# 🖥️ Práctica 10 (Proyecto Final) — Control PID de Temperatura con HMI Nextion (ESP32)

![Microcontrolador](https://img.shields.io/badge/Microcontrolador-ESP32-blue)
![Control](https://img.shields.io/badge/Control-PID%20%2B%20Anti--Windup-red)
![HMI](https://img.shields.io/badge/HMI-Nextion%20(UART%20Serial2)-blueviolet)
![Grupo](https://img.shields.io/badge/Grupo-IME%20702-orange)

Proyecto final de la asignatura de **Sistemas Embebidos** implementado con 
**ESP32**, sensor analógico **LM35**, **servomotor** acoplado mecánicamente a un 
**dimmer** para regular la potencia de un **foco de 100 W** dentro de una caja, y 
una **interfaz HMI Nextion** por **UART (`Serial2`)** para visualizar variables, 
modificar `SP`, `Kp`, `Ki` y `Kd` en tiempo real y graficar el proceso[cite: 176, 181, 182, 183].

---

## 📌 Asignación de Pines

| Componente | Pin / Terminal | Pin del ESP32 | Función |
| :--- | :--- | :--- | :--- |
| **Sensor LM35** | Salida analógica | `GPIO 35` | Lectura de temperatura interna (`10 mV/°C`, promedio de 7 muestras con offset de `400 mV`) |
| **Servomotor** | Señal PWM (`50 Hz`) | `GPIO 13` | Ángulo (`5°` a `175°`) acoplado mecánicamente a la perilla del dimmer |
| **Nextion HMI** | `RX` del ESP32 (`TX` pantalla) | `GPIO 27` | Recepción de comandos y parámetros vía `Serial2` (`9600` baudios) |
| **Nextion HMI** | `TX` del ESP32 (`RX` pantalla) | `GPIO 26` | Envío de etiquetas (`tTemp`, `tSP`, `tErr`, `tout`, `tMsg`) y gráfica (`ID 6`, terminador `0xFF 0xFF 0xFF`)[cite: 183, 186, 191, 193] |

---

## ⚙️ Arquitectura, HMI Nextion y Control PID

* **Interfaz HMI y gráfica:** Reemplaza el teclado matricial y la LCD I2C de la 
  práctica anterior por una pantalla Nextion que muestra temperatura real, *Set Point*, 
  error, salida (`0–100%`) y gráfica con tres curvas (`0`: temperatura real, `1`: *Set Point*, 
  `2`: error)[cite: 185, 193].
* **Recepción de parámetros:** Lee tramas terminadas en `0xFF` desde `Serial2` (buffer de 64 bytes) 
  para las etiquetas `SP:`, `KP:`, `KI:` y `KD:` (dividiendo entre `10` los valores de `Ki` y `Kd` recibidos)[cite: 188, 191, 192].
* **PID discreto (`Ts = 3.0 s`):** Calcula $P = K_p \cdot \text{Error}$, acumulación integral 
  discreta con protección *anti-windup* y saturación de salida entre `0%` y `100%` mapeada al servomotor[cite: 189, 192, 193].
* **Nota de implementación:** Se utilizó el sensor **LM35** y el control de calentamiento 
  mediante **foco de 100 W + dimmer + servomotor** (sin etapa de celda Peltier)[cite: 182, 183].

---

## ⚠️ Notas de Seguridad y Montaje

* **Seguridad en 120 V AC y foco de 100 W:** Aísla adecuadamente las conexiones 
  del dimmer y el foco de 100 W, verifica la sujeción mecánica del servomotor al 
  dimmer y manipula el circuito únicamente sin energía[cite: 180, 182, 183].
* **Tierra común y alimentación:** Comparte la referencia de tierra (`GND`) entre 
  los circuitos de control y utiliza una alimentación adecuada para los componentes 
  (en el reporte se indica `6 V` y `0.75 A` para la etapa de alimentación)[cite: 182, 185].

---

## 👥 Autores y Créditos

* **Alejandro Almanza Perez** (Matrícula: `24033177`)
* **Vanessa Guadalupe Soria Zavala** (Matrícula: `24030215`)
* **Adán Rodriguez Ortiz** (Matrícula: `24033563`)

**Institución:** Universidad Politécnica del Bicentenario (UPB) — Silao, Guanajuato  
**Asignatura:** Sistemas Embebidos (Grupo IME 702)  
**Docente:** Hugo Antonio Méndez Guzmán[cite: 173, 174]
