# Proyecto Final: Métodos Numéricos con STM32 + ESP32

**Bisección (RLC Transitorio) + Gauss-Jordan (Análisis de Mallas)**

**Alumno:** Iker Emiliano García Barrera  
**Materia:** Métodos Numéricos

---

## 📋 Descripción del Proyecto

Este proyecto implementa **dos métodos numéricos fundamentales** utilizando hardware embebido (STM32 Blackpill) con interfaz web moderna (ESP32):

### PARTE 1: Método de Bisección
Resuelve la ecuación de un circuito RLC en estado transitorio.

### PARTE 2: Método de Gauss-Jordan
Resuelve sistemas de ecuaciones lineales 6x6 para análisis de mallas.

---

## 🔧 PARTE 1: Bisección (RLC Transitorio)

### Ecuación RLC Transitoria

```
f(R) = e^(-(R/2L)t) × cos[√(1/LC - (R/2L)²)t] - q/q0 = 0
```

**Objetivo:** Encontrar el valor de resistencia R que satisface la ecuación para condiciones dadas.

### Criterio de Convergencia

```
εs = (0.5 × 10^(2-n))%

Donde:
- n = número de cifras significativas
- εa = error aproximado = |(b-a)/c| × 100%
- Convergencia cuando: εa ≤ εs
- Límite máximo: 50 iteraciones
```

---

## 🔧 PARTE 2: Gauss-Jordan (Análisis de Mallas)

### Sistema de Ecuaciones

```
[R1  0    R6  0  0  R5] [I12] =  [VCC]
[0    R2  R6  R3  R1  0] [I23] =  [0]
[1   -1   -1  0  0  0] [I25] = [0]
[0    1    0  -1  0  0] [I34] =  [0]
[0    0    0  1  -1  0] [I45] =  [0]
[0    0    1  0  1  -1] [I56] =  [0]
```

**Objetivo:** Encontrar las corrientes de malla I1, I2, ..., I6 para un circuito con 6 mallas.

### Algoritmo

1. **Pivoteo parcial**: Seleccionar el mayor elemento de cada columna
2. **Normalización**: Dividir fila por el pivote (diagonal = 1)
3. **Eliminación**: Hacer ceros en toda la columna excepto el pivote
4. **Solución**: Matriz identidad con resultados en última columna

---

## 🏗️ Arquitectura del Sistema

```
[PC/Móvil] ←WiFi→ [ESP32] ←UART→ [STM32 Blackpill] ←I2C→ [LCD 16x2]
```

### Componentes

1. **STM32 Blackpill F401/F411**: Procesamiento de Bisección y Gauss-Jordan
2. **ESP32**: Servidor web + WebSocket + Puente UART
3. **LCD I2C 16x2**: Visualización local de resultados
4. **Interfaz Web**: Control remoto con gráficas en tiempo real

---

## 🔌 Conexiones de Hardware

### STM32 Blackpill ↔ ESP32 (UART)
| STM32 Pin | Función | ESP32 Pin |
|-----------|---------|-----------|
| PA9 (TX1) | TX      | GPIO16 (RX2) |
| PA10 (RX1)| RX      | GPIO17 (TX2) |
| GND       | GND     | GND |

**Baud Rate:** 9600 bps

### STM32 Blackpill ↔ LCD I2C
| STM32 Pin | Función | LCD I2C |
|-----------|---------|---------|
| PB6       | SCL (I2C1) | SCL |
| PB7       | SDA (I2C1) | SDA |
| 5V        | VCC     | VCC |
| GND       | GND     | GND |

**Dirección I2C:** 0x27 (PCF8574)  
**Frecuencia:** 100 kHz (standard mode)

---

## 📊 Parámetros de Entrada

El sistema solicita los siguientes parámetros:

### Parámetros del Circuito
- **L** (Inductancia): Henrios (H), ej: 0.001 (1 mH)
- **C** (Capacitancia): Faradios (F), ej: 0.000001 (1 µF)
- **q/q0** (Relación de carga): Adimensional, ej: 0.5
- **t** (Tiempo): Segundos (s), ej: 0.01

### Parámetros del Método
- **Intervalo [a, b]**: Límites para buscar R (Ohms)
- **Cifras significativas (n)**: Define la tolerancia εs automáticamente

---

## 🖥️ Uso del Sistema

### Opción 1: Interfaz Web (Recomendada)

1. **Flashear ESP32** con `ESP32_Bridge_Arduino.ino`
2. **Conectar a WiFi:**
   - SSID: `RLC_Calculator`
   - Password: `rlc12345`
3. **Abrir navegador:** `http://192.168.4.1`
4. **Ingresar parámetros** en el formulario web
5. **Ver resultados** en tiempo real con gráfica de convergencia

### Opción 2: Comandos UART (Terminal)

Conectar terminal serial a ESP32 o STM32 (9600 baud):

#### PARTE 1: Bisección

```bash
MODO 1               # Activar modo Bisección
L 0.001              # Inductancia 1mH
C 0.000001           # Capacitancia 1µF
QQ0 0.5              # Relación q/q0
T 0.01               # Tiempo 10ms
INTERVALO 0 100      # Buscar R entre 0-100 Ohms
CIFRAS 4             # 4 cifras significativas (εs = 0.05%)
EJECUTAR             # Iniciar cálculo bisección
```

#### PARTE 2: Gauss-Jordan (Sistema 6x6)

```bash
MODO 2               # Activar modo Gauss-Jordan
RESET                # Limpiar matriz (opcional)
M 0 0 10.5           # Matriz[0][0] = 10.5 (fila 0, col 0)
M 0 1 -2.3           # Matriz[0][1] = -2.3
M 1 0 -1.5           # Matriz[1][0] = -1.5
M 1 1 8.2            # Matriz[1][1] = 8.2
...                  # Continuar llenando matriz 6x6
V 0 12.0             # Vector[0] = 12.0 V (voltaje malla 1)
V 1 -5.5             # Vector[1] = -5.5 V (voltaje malla 2)
...                  # Continuar hasta V[5]
MOSTRAR              # Ver matriz actual
RESOLVER             # Calcular corrientes I1...I6
MENU                 # Ver comandos disponibles
```

---

## 📈 Salida del Sistema

### En UART/Web
- Tabla iterativa con columnas:
  - Iteración
  - R_a (límite inferior)
  - R_b (límite superior)
  - R_c (punto medio - aproximación)
  - f(R_c) (valor de la función)
  - εa(%) (error aproximado)
- **Resistencia aproximada R** (Ohms)
- **Número de iteraciones**
- **Error aproximado final εa**
- **Tolerancia utilizada εs**
- **R crítica teórica** = 2√(L/C)
- **Estado de convergencia** (✓ Exitosa / ✗ No convergió)

### En LCD I2C (16x2)
```
Línea 1: R=XX.XXX Ohm
Línea 2: n=X OK        (si converge)
```

```
Línea 1: NO CONVERG
Línea 2: R~XX.XXX Ohm  (si no converge)
```

### En Gráfica Web (Chart.js)
- **Eje X**: Número de iteración (1, 2, 3, ...)
- **Eje Y**: Valor de R en Ohms (muestra convergencia)
- Escalado dinámico: muestra hasta 100 iteraciones por defecto
- Si > 100, escala automáticamente
- Línea gris con área sombreada (tema oscuro)

---

## 🎨 Características de la Interfaz Web

### Diseño
- **Tema**: Oscuro con acentos grisáceos (#1a1a1a, #2d2d2d, #6c757d)
- **Responsivo**: Adaptable a móviles y tablets
- **Modo DEMO**: Disponible en `demo_interfaz.html` (sin hardware)

### Funcionalidades
- Formulario con validación de datos
- Gráfica de convergencia en tiempo real
- Lista de iteraciones en vivo
- Historial de últimos 5 cálculos
- Indicadores de estado (calculando, completado, error)
- WebSocket para comunicación bidireccional

---

## 📁 Estructura del Proyecto

```
Biseccion_Blackpill_ESP32/
├── STM32_Blackpill/
│   ├── main.c              # Algoritmo de bisección RLC
│   ├── conf.c/h            # Configuración periféricos
│   ├── comusart.c/h        # Driver UART
│   ├── I2C.c/h             # Driver I2C
│   └── lcdi2c.c/h          # Driver LCD I2C
├── ESP32_Bridge_Arduino/
│   ├── ESP32_Bridge_Arduino.ino        # Servidor web + WebSocket
│   └── ESP32_Bridge_Arduino_simple.ino.bak  # Backup bridge simple
├── demo_interfaz.html      # Demo sin hardware
├── README.md               # Este archivo
└── QUICKSTART.md           # Guía rápida
```

---

## 🔧 Compilación y Flasheo

### STM32 Blackpill
**Opción A: Keil µVision (Recomendado)**
1. Abrir Keil µVision
2. New Project → Seleccionar STM32F401/F411
3. Agregar todos los archivos `.c` y `.h` de `STM32_Blackpill/`
4. Configurar includes: `CMSIS`, `Device`
5. Build (F7)
6. Flash con ST-Link o USB DFU

**Opción B: Makefile + ARM GCC**
```bash
cd STM32_Blackpill
make
make flash  # Con ST-Link conectado
```

### ESP32
**Arduino IDE:**
1. Instalar ESP32 board manager
2. Instalar librerías:
   - `WebServer` (incluida)
   - `WebSocketsServer` by Links2004
3. Abrir `ESP32_Bridge_Arduino.ino`
4. Seleccionar board: "ESP32 Dev Module"
5. Upload

**PlatformIO:**
```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps = 
    Links2004/WebSockets @ ^2.3.6
```

---

## 🧪 Ejemplo de Uso Completo

### Caso: Encontrar R en circuito subamortiguado

**Parámetros:**
- L = 0.001 H (1 mH)
- C = 0.000001 F (1 µF)
- q/q0 = 0.5 (carga al 50%)
- t = 0.01 s (10 ms)
- Intervalo: [0, 100] Ohms
- Cifras significativas: 4 (εs = 0.05%)

**Proceso:**
1. Web: Ingresar parámetros y clic en "CALCULAR"
2. ESP32 envía por UART: `L 0.001`, `C 0.000001`, `QQ0 0.5`, `T 0.01`, `INTERVALO 0 100`, `CIFRAS 4`, `EJECUTAR`
3. STM32 calcula bisección (aprox. 15-20 iteraciones)
4. Resultados regresan por UART al ESP32
5. WebSocket actualiza navegador en tiempo real
6. LCD muestra resultado final

**Resultado Esperado:**
- R ≈ 63.245 Ω (cerca de R_crítica = 63.246 Ω)
- Iteraciones: ~17
- Error final εa < 0.05%
- Estado: ✓ CONVERGENCIA EXITOSA

---

## 🛠️ Solución de Problemas

### No hay comunicación UART
- Verificar cables TX↔RX cruzados
- Comprobar GND común
- Verificar baud rate 9600 en ambos lados

### LCD no enciende
- Verificar dirección I2C (0x27 o 0x3F)
- Ajustar potenciómetro de contraste
- Revisar conexiones SDA/SCL

### ESP32 no crea WiFi
- Esperar 10 segundos después de flash
- Verificar SSID "RLC_Calculator" en lista de redes
- Resetear ESP32

### No converge
- Verificar intervalo [a,b] contiene la raíz
- Aumentar cifras significativas (n más bajo = tolerancia más amplia)
- Verificar parámetros L, C, q/q0, t son realistas

---

## 📚 Referencias Técnicas

- **Método de Bisección**: Burden & Faires, Numerical Analysis
- **Circuitos RLC**: Sedra & Smith, Microelectronic Circuits
- **STM32 Reference Manual**: RM0368 (F401/F411)
- **ESP32 Datasheet**: Espressif Systems
- **Chart.js Documentation**: https://www.chartjs.org/

---

## 📝 Notas del Proyecto

- Código modular y comentado según requisitos
- Validación automática de intervalos (Teorema del Valor Intermedio)
- Manejo de casos especiales (sobreamortiguado vs subamortiguado)
- Sistema robusto con detección de errores
- Interfaz de usuario intuitiva y profesional

---

## 👨‍💻 Autor

**Iker Emiliano García Barrera**  
Proyecto Final - Métodos Numéricos  
2026

---

## 📄 Licencia

Este proyecto es de uso educativo.
