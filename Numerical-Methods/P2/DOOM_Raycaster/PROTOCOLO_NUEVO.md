# NUEVO PROTOCOLO UART - Separado con espacios y X

## 📋 Cambio de Protocolo

**ANTES (causaba problemas):**
```
P22<ENTER>          → Solo recibía "P"
0.00755<ENTER>      → Solo recibía "0"
```

**AHORA (robusto):**
```
P 2 2 X             → Cada dígito separado, X como final
0 . 0 0 7 5 5 X    → Cada carácter separado, X como final
```

## 🎯 Comandos Disponibles

### 1. Mostrar Gráfica
```
G X
```
→ Entra a modo gráfica RLC

### 2. Salir de Gráfica
```
Q X
```
→ Vuelve a modo WASD

### 3. Establecer Puntos de Muestreo Newton
```
P <digit1> <digit2> X
```
Ejemplos:
- `P 1 5 X` → 15 puntos
- `P 2 2 X` → 22 puntos
- `P 9 X` → ERROR (usa dos dígitos: `P 0 9 X`)
- `P 2 5 X` → 25 puntos (máximo)

### 4. Evaluar Punto en la Gráfica
```
<digit> <.> <digit> ... X
```
Ejemplos:
- `0 . 0 0 5 X` → 0.005 segundos (5 ms)
- `0 . 0 0 7 5 5 X` → 0.00755 segundos (7.55 ms)
- `0 . 0 0 1 X` → 0.001 segundos (1 ms)

**Rango válido:** 0.00005 a 0.010 segundos (0.05 ms a 10 ms)

## 🧪 Secuencia de Prueba

### Terminal UART (9600 baud):
```
G X<ENTER>              → Entra a gráfica
P 1 5 X<ENTER>          → 15 puntos de muestreo
0 . 0 0 3 X<ENTER>      → Punto en 3 ms → Rojo aparece
0 . 0 0 7 X<ENTER>      → Punto en 7 ms → Rojo se mueve
P 2 0 X<ENTER>          → 20 puntos (recalcula gráfica)
0 . 0 0 5 X<ENTER>      → Punto en 5 ms
Q X<ENTER>              → Salir
```

### Web http://192.168.4.1:
```
1. Click botón "P" → Envía "P X" (probablemente)
2. Ingresa "15" en campo Puntos → Envía "1 5 X"
3. Ingresa "0.005" en campo Tiempo → Envía "0 . 0 0 5 X"
4. Click "Evaluar"
```

## 📡 Cómo Funciona Internamente

### STM32 recibe:
```
P 2 2 X
↓ ↓ ↓ ↓ 
P 2 2 X (caracteres separados)
```

### uart_input.c procesa:
1. `P` → command_type = 'P', number_index = 0
2. ` ` → ignorado (espaciador)
3. `2` → number_buffer[0] = '2'
4. ` ` → ignorado
5. `2` → number_buffer[1] = '2'
6. ` ` → ignorado
7. `X` → finaliza: atoi("22") = 22 → Cambia a 22 puntos

### Ventajas:
✅ Cada carácter va separado (no se pierden)
✅ X es marcador de final inequívoco
✅ Espacios son ignorados (robusto a interferencias)
✅ Fácil de parsear byte a byte

## 🔧 Archivos Modificados

1. `Core/Src/uart_input.c` - Parseador actualizado
2. `DOOM/DOOM.ino` - Envía en nuevo formato

## ⚙️ Compilación y Prueba

1. Recompila STM32
2. Flashea
3. Abre terminal serial @ 9600 baud
4. Envía: `G X`
5. Envía: `P 1 5 X`
6. Envía: `0 . 0 0 5 X`
7. Deberías ver:
   - Panel en esquina superior izquierda
   - Punto rojo en la gráfica
   - Si cambias 0.005 por 0.007, punto se mueve

**Estado:** ✅ Listo para compilar
