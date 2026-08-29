# Guía: Monitor VGA virtual en tiempo real con Verilator

## Objetivo
Visualizar en una ventana de PC (sin monitor físico VGA) la imagen que genera tu módulo `VGA.v` usando simulación con Verilator.

---

## 1) Idea general (qué está pasando)
Un monitor VGA real recibe sincronías (`hsync`, `vsync`) y color (`r`, `g`, `b`) en cada ciclo de píxel.

En simulación, el testbench C++ hace de “monitor virtual”:
1. avanza el reloj (`clk`),
2. lee `x`, `y`, `r`, `g`, `b`, `hsync`, `vsync`,
3. guarda cada píxel en un framebuffer de 640x480,
4. cuando detecta fin de cuadro, dibuja ese framebuffer en una ventana SDL2.

Resultado: ves la salida de VGA en tiempo real.

---

## 2) Requisitos en el diseño Verilog
Tu módulo debe cumplir:
- contadores de barrido (`x`, `y`) con totales de 800x525 para 640x480@60,
- sincronías activas en bajo en sus ventanas,
- color válido solo en zona visible (`x < 640` y `y < 480`),
- reloj de píxel coherente (en simulación puedes usar un reloj lógico y solo respetar la secuencia temporal).

Si esto no se cumple, la ventana puede mostrar imagen inestable o negra.

---

## 3) Requisitos en Linux
Instala:
- Verilator
- compilador C++
- SDL2

Comando:

sudo apt update && sudo apt install -y verilator libsdl2-dev build-essential

---

## 4) Flujo de trabajo recomendado
### Paso A: testbench con SDL2
Crea un testbench C++ (por ejemplo `tb_vga_sdl.cpp`) que:
- inicialice SDL2 (ventana, renderer, texture),
- simule `clk` y `rst`,
- en cada ciclo lea señales del DUT,
- convierta color de 3 bits por canal a 8 bits por canal,
- escriba el píxel en un buffer de 640x480,
- detecte fin de frame y actualice la textura/ventana,
- procese eventos (cerrar ventana con la X o ESC).

### Paso B: compilar
Desde esta carpeta:

`/home/tostada105/Proyects/Escuela/Verilog/VGA`

Compila con:

verilator --cc VGA.v --exe tb_vga_sdl.cpp --build --top-module VGA \
  -CFLAGS "$(pkg-config --cflags sdl2)" \
  -LDFLAGS "$(pkg-config --libs sdl2)"

### Paso C: ejecutar
Ejecuta el binario generado:

./obj_dir/VVGA

Se abrirá la ventana con el framebuffer en tiempo real.

### Paso D: explicación paso a paso (qué hace internamente)
1. Se crea el DUT (`VGA`) en C++.
2. Se inicializa `rst=1` unos ciclos para arrancar contadores en cero.
3. El testbench hace un tick completo (`clk=0` y luego `clk=1`) y evalúa el DUT.
4. En cada `posedge`, el DUT actualiza `x`, `y`, `hsync`, `vsync`, `r`, `g`, `b`.
5. Si `x<640` y `y<480`, se escribe el píxel en el framebuffer de la ventana.
6. Se detecta inicio de nuevo frame (`x==0 && y==0`) y se presenta textura en SDL2.
7. Se repite el ciclo y se procesan eventos (cerrar ventana o ESC).

Archivo de referencia del testbench:

[VGA/tb_vga_sdl.cpp](VGA/tb_vga_sdl.cpp)

---

## 5) Cómo mapear señales VGA al framebuffer
- Usa `x` como columna y `y` como fila.
- Solo escribe píxel si está en área visible.
- Ignora porches/sync para dibujar imagen (solo sirven para temporización).
- Convierte cada canal de 3 bits a 8 bits para pintar en pantalla.

Ejemplo conceptual de escala:
- 0..7 (3 bits) → 0..255 (8 bits)

---

## 6) Cómo detectar fin de cuadro en el testbench
Opciones prácticas:
1. detectar flanco de `vsync`, o
2. detectar cuando `x` y `y` vuelven al origen de cuadro.

Al detectar fin de cuadro:
- subes el framebuffer a textura SDL,
- presentas en ventana,
- opcionalmente limitas FPS para no saturar CPU.

---

## 7) Validación mínima (checklist)
Verifica visualmente y por señales:
- `x` recorre 0..799,
- `y` recorre 0..524,
- `y` incrementa solo al terminar línea,
- `hsync` y `vsync` con pulso activo en bajo,
- en zona no visible, color negro,
- imagen estable cuadro a cuadro.

---

## 8) Problemas típicos y causa
- Ventana negra:
  - nunca entras a área visible,
  - reset permanente,
  - reloj no avanza.
- Imagen corrida o inestable:
  - errores en `H_TOTAL`/`V_TOTAL` o en ventanas de sync.
- Colores raros:
  - conversión incorrecta de 3 bits a 8 bits.
- Uso alto de CPU:
  - falta límite de FPS o bucle sin espera.

---

## 9) Extensiones útiles
- Guardar un frame a PNG/PPM para depuración.
- Añadir zoom 2x/3x en la ventana SDL.
- Mostrar overlay con frame count o FPS.
- Probar patrones: barras, tablero, gradientes.

---

## 10) Resumen corto
Sí, se puede crear un “monitor virtual” en Verilator.
La combinación Verilator + SDL2 te permite ver tu VGA en vivo, depurar tiempos y validar imagen sin hardware de pantalla VGA real.
