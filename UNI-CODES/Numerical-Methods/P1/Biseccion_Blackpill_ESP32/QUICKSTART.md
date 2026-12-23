# ⚡ QUICK START - Proyecto Métodos Numéricos

**Bisección + Gauss-Jordan en 5 minutos**

---

## 📦 Lo que necesitas

✅ STM32 Blackpill F401 o F411  
✅ ESP32 DevKit  
✅ LCD I2C 16x2 (dirección 0x27)  
✅ 6 cables Dupont  
✅ Cable USB (para ESP32)  
✅ Keil µVision o ST-Link

---

## 🔌 Paso 1: Conectar Hardware (2 min)

### Conexión 1: STM32 ↔ ESP32
```
STM32 PA9  → ESP32 GPIO16
STM32 PA10 → ESP32 GPIO17
GND        → GND
```

### Conexión 2: STM32 ↔ LCD I2C
```
STM32 PB6 → LCD SCL
STM32 PB7 → LCD SDA
5V        → LCD VCC
GND       → LCD GND
```

**Total: 6 cables**

---

## 💾 Paso 2: Flashear ESP32 (1 min)

1. Abrir Arduino IDE
2. Instalar librería: `WebSocketsServer` by Links2004
3. Abrir `ESP32_Bridge_Arduino/ESP32_Bridge_Arduino.ino`
4. Seleccionar: Board "ESP32 Dev Module", Port COM
5. Upload ⬆️

---

## 🔨 Paso 3: Compilar STM32 (1 min)

**Keil:**
1. Nuevo proyecto → STM32F401/F411
2. Agregar archivos de `STM32_Blackpill/`
3. Build (F7)
4. Flash con ST-Link

---

## 🌐 Paso 4: Usar Interfaz Web (1 min)

1. Conectar WiFi: `RLC_Calculator` (password: `rlc12345`)
2. Abrir: `http://192.168.4.1`
3. Ingresar valores:
   - L: `0.001`
   - C: `0.000001`
   - q/q0: `0.5`
   - t: `0.01`
   - Intervalo: `[0, 100]`
   - Cifras: `4`
4. Clic: **CALCULAR RESISTENCIA**
5. Ver resultado: `R ≈ 63.2 Ω`

---

## 🧪 Modo DEMO (sin hardware)

Abrir `demo_interfaz.html` en navegador → Ver interfaz completa simulada

---

## 🐛 Troubleshooting

| Problema | Solución |
|----------|----------|
| No aparece WiFi | Esperar 10s, resetear ESP32 |
| LCD apagado | Ajustar potenciómetro contraste |
| No converge | Verificar intervalo contiene raíz |

---

## 📱 Comandos UART Rápidos

### Modo 1: Bisección (RLC)

```bash
MODO 1
L 0.001
C 0.000001
QQ0 0.5
T 0.01
INTERVALO 0 100
CIFRAS 4
EJECUTAR
```

### Modo 2: Gauss-Jordan (6x6)

```bash
MODO 2
RESET
M 0 0 10
M 0 1 -2
V 0 12
... (ver EJEMPLO_GAUSS_JORDAN.md)
MOSTRAR
RESOLVER
```

**Listo! 🎉**
