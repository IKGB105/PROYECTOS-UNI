# FIR Filter (Verilog)

A finite impulse response (FIR) low-pass filter, parameterized (32 taps, 16-bit signed samples by default), with coefficients generated in Python and loaded into the RTL via `$readmemh`.

![Frequency response](docs/frequency_response.png)

## Features
- Parameterized tap count (`NUM_COEF`) and data width (`DATA_WIDTH`)
- Hamming-windowed coefficient design (`scripts/generate_coefficients.py`), instead of a naive rectangular-window sinc truncation, to keep the Gibbs-phenomenon ripple down
- cocotb + Verilator test harness (`sim/`)

## Project structure
- `rtl/fir_filter.v` — the filter itself: a shift register plus a MAC (multiply-accumulate) over `NUM_COEF` taps
- `scripts/generate_coefficients.py` — generates `coefficients/coefficients.hex` for a target cutoff frequency
- `coefficients/coefficients.hex` — the actual coefficient values the RTL loads at simulation start
- `sim/` — cocotb testbench (`test_fir.py`) and Verilator runner (`test_runner.py`)
- `docs/Apuntes.md` — my own notes working through the DSP theory (convolution theorem, ideal sinc filter, windowing, Gibbs phenomenon) before writing any RTL
- `docs/frequency_response.png` — measured frequency response of the generated coefficients

## Design flow
1. Derive the ideal (sinc) impulse response for the target cutoff frequency
2. Apply a Hamming window to truncate it without introducing excessive ripple
3. Quantize to fixed-point and emit as a `.hex` coefficient file
4. RTL loads the coefficients via `$readmemh` and implements the convolution as a shift register + MAC

## Current scope
The cocotb testbench currently exercises clocking only — it doesn't yet assert against expected filtered output. The design itself is functionally complete and was reasoned through carefully (see `docs/Apuntes.md`), but writing real output assertions is the obvious next step if this gets picked back up.
