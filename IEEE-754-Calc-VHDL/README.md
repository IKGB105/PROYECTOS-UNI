# IEEE-754-Calculator-VHDL

A collection of VHDL modules for IEEE 754 single-precision (32-bit) floating-point conversion, arithmetic operations, and supporting logic. This project includes testbenches for simulation and verification of each module.

![GTKWave view of b2f_tb.vcd — the b2f module doubling val_a each clock to build the binary fraction](images/gtkwave-b2f-waveform.png)

## Features

- IEEE 754 floating-point conversion modules
- Arithmetic operations (addition/subtraction)
- Leading zero counter (CLZ)
- Comprehensive testbenches for all modules

## Project Structure

| File                | Entity             | Function                                                        |
|---------------------|--------------------|-----------------------------------------------------------------|
| `clz.vhd`           | `clz`              | Counts leading zeros in a 32-bit vector                         |
| `b2f.vhd`           | `b2f`              | Converts a scaled decimal fraction (base 10000) to 40-bit binary|
| `IEEE.vhd`          | `FloatingPoint`    | Generates IEEE 754 number from sign, integer, and fraction      |
| `IEEE Conv.vhd`     | `IEEEConv`         | Decomposes IEEE 754 value into sign, integer, and scaled fraction|
| `suma.vhd`          | `Sumador`          | Adds/subtracts two IEEE 754 operands and renormalizes result    |
| `b2f_tb.vhd`        | `b2f_tb`           | Testbench for decimal-to-binary fraction converter              |
| `IEEE Conv_tb.vhd`  | `IEEEConv_tb`      | Testbench for IEEE 754 decomposition                           |
| `tb.vhd`            | `FloatingPoint_tb` | Testbench for IEEE 754 generator                               |
| `tb2.vhd`           | `tb_FloatingPoint` | Additional testbench with direct cases                         |

## Design Flow

### 1. Decimal Fraction to Binary Conversion

The `b2f` module receives a scaled decimal fraction:

- `0` represents `.0000`
- `2500` represents `.2500`
- `5000` represents `.5000`
- `9999` represents `.9999`

The module applies successive multiplications by 2 to construct a 40-bit binary output. The constant `Decimal = 10000` indicates the four-decimal scaling.

### 2. Normalization and IEEE 754 Generation

The `FloatingPoint` module takes sign, integer, and binary fraction inputs to generate a normalized IEEE 754 single-precision value.

### 3. IEEE 754 Decomposition

The `IEEEConv` module extracts the sign, integer, and scaled fraction from a 32-bit IEEE 754 value.

### 4. Arithmetic Operations

The `Sumador` module performs addition or subtraction of two IEEE 754 operands, including renormalization of the result.

## Getting Started

1. Open the VHDL files in your preferred HDL simulator (e.g., ModelSim, GHDL).
2. Compile the modules and their corresponding testbenches.
3. Run the testbenches to verify the functionality of each module.

## Usage Example

To simulate floating-point addition:

1. Compile `IEEE.vhd`, `suma.vhd`, and `tb.vhd` in your simulator.
2. Run the simulation for `tb.vhd` and observe the results.

## License


This project is licensed under the MIT License.

The `clz` block is used to detect the position of the first significant `1` in order to calculate the exponent and adjust the mantissa.

### 3. IEEE 754 Number Generation

The `FloatingPoint` entity combines:

- `Sign`
- `Intg` (32-bit integer part)
- `Fract` (14-bit fraction, scaled in base 10000)

With this information, it calculates:

- sign bit
- 8-bit biased exponent
- 23-bit mantissa
- final 32-bit IEEE word

### 4. Inverse Conversion

The `IEEEConv` entity takes an IEEE 754 word and extracts:

- sign
- integer part
- fraction as a scaled output to represent 4 decimals

### 5. IEEE 754 Addition

The `Sumador` entity:

- separates sign, exponent, and mantissa of two operands
- aligns exponents
- adds or subtracts mantissas according to the sign
- normalizes the result
- reconstructs the final IEEE value

## Relevant Inputs and Outputs

### `FloatingPoint`

- `Intg`: integer part (32 bits)
- `Fract`: fractional part, scaled (14 bits)
- `Sign`: number sign
- `IEEE`: final output in 32-bit IEEE 754 format

Conceptual example:

- number `25.1250`
- `Sign = '0'`
- `Intg = 25`
- `Fract = 1250`

### `IEEEConv`

- input `IEEE`: 32-bit IEEE 754 word
- output `signa` or `Sign`: extracted sign
- output `Intg`: reconstructed integer part
- output `Frac`: fraction scaled to 4 decimals

### `Sumador`

- `Val1`, `Val2`: 32-bit IEEE 754 operands
- `R7Sum`: 32-bit IEEE 754 result

## Compilation and Simulation

If you use GHDL, a reasonable compilation sequence is:

```sh
ghdl -a --std=08 clz.vhd
ghdl -a --std=08 b2f.vhd
ghdl -a --std=08 IEEE.vhd
ghdl -a --std=08 "IEEE Conv.vhd"
ghdl -a --std=08 suma.vhd
ghdl -a --std=08 b2f_tb.vhd
ghdl -a --std=08 "IEEE Conv_tb.vhd"
ghdl -a --std=08 tb.vhd
ghdl -a --std=08 tb2.vhd
```

To run a testbench:

```sh
ghdl -e --std=08 b2f_tb
ghdl -r --std=08 b2f_tb --vcd=b2f_tb.vcd

ghdl -e --std=08 IEEEConv_tb
ghdl -r --std=08 IEEEConv_tb --vcd=ieeeconv_tb.vcd

ghdl -e --std=08 FloatingPoint_tb
ghdl -r --std=08 FloatingPoint_tb --vcd=floatingpoint_tb.vcd

ghdl -e --std=08 tb_FloatingPoint
ghdl -r --std=08 tb_FloatingPoint --vcd=tb2.vcd.vcd
```

In ModelSim or Questa, it is recommended to compile in the same order and then run each testbench separately.

## Notes

Upon reviewing the files, there are signs that some testbenches correspond to an earlier version of the interfaces:

- `IEEE.vhd` defines `FloatingPoint` with `Intg` ports of 32 bits and `Fract` of 14 bits.
- `tb.vhd` and `tb2.vhd` instantiate `FloatingPoint` using `Val` and `Fract` of 32 bits.
- `IEEE Conv.vhd` declares an additional `R7` input, but `IEEE Conv_tb.vhd` does not handle it.
- `IEEE Conv_tb.vhd` uses `Intg` of 24 bits, while `IEEEConv` declares `Intg` of 32 bits.

Before running all simulations together, it is advisable to align port names and widths between entities and testbenches.

## Current Scope

The project focuses on the basic flow of conversion and addition. There is no complete handling of IEEE 754 special cases such as:

- NaN
- infinity
- full subnormals
- fine rounding with all guard, round, and sticky cases

For an exam or practice, the code documents the main idea well: separating, normalizing, converting, and recomposing floating-point numbers in hardware.