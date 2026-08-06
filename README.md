
# BJT Transistor Calculator

This project is a comprehensive calculator for Bipolar Junction Transistors (BJTs), developed in Python. It is designed to assist students, engineers, and electronics enthusiasts in analyzing and solving a wide range of BJT-related problems.

![BJT amplifier design: DC load line and AC excursion, both checked against SOA](images/bjt-load-line-and-ac-excursion.png)

## Features

- **DC and AC Analysis:** Perform detailed calculations for both direct current (DC) and alternating current (AC) analysis of BJT circuits.
- **Parameter Calculation:** Compute key transistor parameters such as current gain (β), collector current (Ic), base current (Ib), emitter current (Ie), and voltage drops.
- **Biasing Configurations:** Supports common BJT biasing methods, including fixed bias, voltage divider bias, and emitter-stabilized bias.
- **User-Friendly Interface:** Simple command-line interface for easy data entry and result interpretation.
- **Educational Tool:** Ideal for learning, teaching, and verifying manual calculations in electronics courses.

## Usage

Run the main script using Python 3:

```bash
python3 calculadora_completa.py
```

Follow the on-screen prompts to input circuit values and select the type of analysis you wish to perform.

### Example session — BJT designer, from desired gain

```
======================================================================
🔌 CALCULADORA DE AMPLIFICADORES CON TRANSISTORES
======================================================================

¿Qué desea hacer?

  DISEÑADORES (calcular resistencias desde especificaciones):
    1. Diseñador BJT
    2. Diseñador MOSFET
    3. Diseñador JFET

  ANALIZADORES (analizar circuito existente):
    4. Analizador BJT
    5. Analizador MOSFET
    6. Analizador JFET

  0. Salir

Seleccione una opción: 1

======================================================================
DISEÑADOR DE AMPLIFICADOR BJT
======================================================================

¿Qué parámetro desea especificar?
  1. Ganancia (VCC se calcula)
  2. VCC (Ganancia se calcula)
Seleccione (1/2): 1

  Ganancia deseada |Av|: 100
  Excursión deseada (V) [Enter para máxima]: 20
  Beta del transistor (típico 100-300): 100
  Corriente de colector ICQ (mA): 15
  Resistencia de carga RL (kΩ) [Enter para calcular]:
  Resistencia de emisor RE (kΩ) [0 para calcular]:
📊 VCC calculado desde excursión: 40.00 V
🎯 Diseñando para ganancia |Av| = 100.0
   RCA = 0.35 kΩ
   RL = 0.69 kΩ
   RC = 0.69 kΩ

⚡ Punto Q:
   ICQ = 57.69 mA
   VCEQ = 0.00 V
   RE = 0.07 kΩ (10% de RCD para estabilidad)

📋 Resistencias calculadas:
   RC = 0.69 kΩ
   RE = 0.07 kΩ
   R1 = 6.12 kΩ
   R2 = 0.81 kΩ
   RL = 0.69 kΩ

¿Desea ver las gráficas? (s/n): s
```

The plot shown above is the graphical output of that last step.

## Requirements

- Python 3.x
- `numpy`, `matplotlib`

## Project Structure

- `calculadora_completa.py` — Main application script containing all calculator logic and user interaction.

## License

This project is licensed under the MIT License. See the LICENSE file for details.

## Author

IKGB
