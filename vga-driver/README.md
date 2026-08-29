# VGA Driver (Verilog)

A VGA timing generator (`VGA.v`) targeting 640×480@60Hz (800×525 total, including porches), verified live with a Verilator + SDL2 "virtual monitor" instead of real VGA hardware.

## How it's verified
`tb_vga_sdl.cpp` is a C++ testbench that acts as the monitor: it clocks the DUT, reads `x`, `y`, `hsync`, `vsync`, `r`, `g`, `b` every cycle, writes visible pixels into a 640×480 framebuffer, and presents that framebuffer in a live SDL2 window on end-of-frame. `GUIA_VERILATOR_VGA_TIEMPO_REAL.md` is the full writeup of that setup — signal requirements, build steps, and the usual failure modes (black window, unstable image, wrong colors) with their causes.

## Files
- `VGA.v` — the timing generator itself
- `tb_vga_sdl.cpp` — Verilator + SDL2 real-time testbench
- `png_to_hex_rgb333.py` / `png_to_hex_rgb888.py` — convert a source image into a `.hex` framebuffer the design can read
- `imagen.hex` / `Image.png` — the test image used to validate output
- `GUIA_VERILATOR_VGA_TIEMPO_REAL.md` — full setup and debugging guide (Spanish)

## Build
```
verilator --cc VGA.v --exe tb_vga_sdl.cpp --build --top-module VGA \
  -CFLAGS "$(pkg-config --cflags sdl2)" \
  -LDFLAGS "$(pkg-config --libs sdl2)"
./obj_dir/VVGA
```
