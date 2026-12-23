# Verilog Projects

Verilog HDL projects and coursework, one project per folder.

| Project | What it is |
|---|---|
| [`fir-filter/`](fir-filter/) | FIR low-pass filter (32 taps, Hamming-windowed), cocotb/Verilator testbench |
| [`vga-driver/`](vga-driver/) | VGA timing generator, verified live with a Verilator + SDL2 virtual monitor |
| [`practice-labs/`](practice-labs/) | Combinational/sequential logic exercises — gates, adders, muxes, flip-flops, counters |
| [`gameboy/`](gameboy/) | Paused: early Game Boy (DMG-01) RTL experiment — clock and memory bus modules only |

The FIR filter is the one I'd point to first — the DSP theory notes in `fir-filter/docs/Apuntes.md` are what made this worth doing, not just the RTL itself.
