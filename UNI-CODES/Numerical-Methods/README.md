# Numerical Methods

Coursework for a Numerical Methods class: homework, practicals, and a final project, all implemented on embedded hardware (STM32 Blackpill + ESP32) rather than just as desktop scripts.

## Contents

- **`Tareas/`** (T1–T8) — weekly homework, mostly C implementations of individual methods
- **`P1/` – `P3/`** — practicals building up to the final project:
  - `P1/Biseccion_Blackpill_ESP32` — bisection method solving an RLC transient circuit, STM32 + ESP32 web interface
  - `P2/DOOM_Raycaster` — raycasting demo on STM32F411 + TFT, numerical-methods-adjacent graphics practical
  - `P3/P3Metodos` — further method implementations on STM32, with an ESP32 VRMS client
- **`PT/`** — final project sources (STM32 Blackpill + TFT test rig)
- **`Carrito/`** — STM32F411-based project (STM32CubeIDE), likely the final hardware demo platform

## Highlight: Final Project

Bisection method (RLC transient response) + Gauss-Jordan (mesh analysis), running on an STM32 Blackpill with an ESP32 serving a web interface. See `P1/Biseccion_Blackpill_ESP32/README.md` for details.
