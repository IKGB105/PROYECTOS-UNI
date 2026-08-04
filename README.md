# CNC Machine Project

This repository documents a university-built CNC machine controlled by an Arduino running GRBL and using Universal Gcode Sender (UGS) to send commands. It contains workflows for turning designs (KiCad, SVG) into G-code, how to operate the machine, calibration guidance, and how to add images and diagrams to this repository.

## Components & Overview
- **Controller**: Arduino (Uno/Pro Micro/ATMega-based board) flashed with **GRBL** firmware.
- **Motor drivers**: e.g., A4988, DRV8825, or similar stepper drivers.
- **Motors**: NEMA stepper motors for X/Y/Z axes.
- **Spindle/Tool**: Router, Dremel, or spindle with appropriate collet and speed control (PWM via GRBL / M3 S<speed>). 
- **Endstops / Limit switches**: For homing and safety.
- **Frame / Mechanics**: Leadscrews or belt drives, linear guides, and rigid frame.

How it works (high-level): design → export → convert to G-code → send G-code with UGS → machine executes moves via GRBL on the Arduino.

## From KiCad to G-code (two common workflows)

Short answer: there is no reliable "direct" path from a `.kicad_pcb` board file to G-code that I would recommend for a real CNC job. The practical workflow is to export from KiCad first, then convert that export into G-code.

A. PCB milling (Gerber → FlatCAM → G-code)
1. In KiCad (PCBNew) generate Gerber files for the copper, drills and board outline (Plot → Gerber).
2. Open the Gerber files in **FlatCAM**. Use FlatCAM to:
	- Isolate copper areas and pads.
	- Create geometry and set milling/tool parameters (tool diameter, cut depth, feed rate).
	- Generate isolation or cutout G-code files for your CNC.
3. Review the generated G-code (visualize and dry-run in simulator or UGS preview).

Best for:
- copper isolation
- drill holes
- board outline cutting
- repeatable PCB milling jobs

B. Vector art / engraving / simple SVG → G-code (Inkscape-based)
1. Export from KiCad as SVG when you want board graphics, logos, text, or outlines that can be represented as vectors.
2. In Inkscape: set document units to millimeters, scale to real size, convert strokes to paths, and clean unnecessary nodes.
3. Options to convert SVG to G-code:
	- Use **Inkscape + gcodetools** extension (or other G-code extensions) to generate engraving/cut G-code.
	- Export SVG/DXF and use a CAM tool (e.g., JSCut, LaserWeb, or a CAM plugin) to produce G-code.
4. Choose tool diameter, feed rate (F), plunge rate, and spindle speed (S or M3/M5 usage) before generating G-code.

Best for:
- logos and artwork exported from KiCad
- text and decorative cuts
- simple board drawings

Not ideal for:
- copper isolation patterns
- drill files
- full PCB manufacturing steps

Notes and tips:
- For PCBs, FlatCAM (Gerber→G-code) gives more reliable copper isolation than directly converting SVGs or trying to go straight from KiCad board data.
- Keep units consistent (mm recommended). Always test at reduced feed rates first.

If you want a "KiCad to G-code" workflow, the safe recommendation is:
1. KiCad → Gerber / Excellon / SVG
2. Gerber → FlatCAM for milling and drilling
3. SVG → Inkscape or the Python script in this repo for engraving/artwork

## Python workflow: SVG vector to G-code for GRBL

If your artwork is already vectorized as SVG, you can generate G-code directly from Python without using Inkscape extensions.

1. Install the dependency:

```bash
pip install -r requirements.txt
```

2. Convert one SVG to G-code:

```bash
python scripts/svg_to_gcode.py "Images/VARCITY FONT/A.svg" --cut-depth -0.5 --safe-z 5 --feed 800 --plunge-feed 200
```

3. Load the generated `.nc` or `.gcode` file in UGS and verify the preview before sending it to the machine.

Useful options in the script:
- `--width-mm` / `--height-mm`: scale the drawing to a final size.
- `--max-segment-mm`: make curves smoother with smaller values.
- `--spindle-speed`: emit `M3 S...` at the start and `M5` at the end.
- `--tool-diameter`: stored as metadata for reference; this first version follows the vector outline and does not do cutter compensation.

Machine-specific flags (important):
- `--invert-z`: use this if your machine has Z+ moving down and Z- moving up. It flips the sign of all Z moves emitted by the script.
- `--max-positive-z N`: when used with `--invert-z`, clamps any positive Z (downwards) to a maximum of `N` mm. Use this if your machine cannot go below a certain positive Z value (example: `1`).

Example for your machine (Z+ baja, Z- sube, sólo puedes bajar hasta Z = 1):

```bash
# produce G-code using inverted Z and clamp deepest allowed positive Z to 1 mm
python scripts/svg_to_gcode.py "Images/VARCITY FONT/A.svg" -o gcode_inverted/VARCITY\ FONT/A.nc --cut-depth -0.5 --safe-z 5 --feed 800 --plunge-feed 200 --invert-z --max-positive-z 1
```

Important GRBL notes from your report:
- Use the correct `$100`, `$101`, `$102` steps/mm.
- Confirm direction with `$3` if an axis moves inverted.
- Set travel limits with `$130`, `$131`, `$132` if you use homing/soft limits.
- Keep `$20=1` for soft limits and `$22=1` for homing if your machine is configured that way.
- Home/origin on the machine must match the left-lower reference used in the drawing workflow.

For the SVGs in `Images/`, this script is a good fit because they are already vector paths rather than raster images.

## Using UGS with GRBL (typical steps)
1. Connect USB from PC to the Arduino running GRBL.
2. In UGS, select the correct serial port and baud rate (GRBL commonly uses `115200`).
3. Click **Open** to connect. If locked by an alarm, send `$X` to unlock.
4. Home machine (if homing switches present) by sending `$H` or using the UGS homing control.
5. Jog to the intended work origin and set work zero in UGS (GUI "Set Zero" or send `G92 X0 Y0 Z0` to set the current position as zero).
6. Load the G-code file and verify with the preview. Start the job when ready.

Common GRBL commands and notes:
- Unlock: `$X`
- Home: `$H` (requires homing enabled in GRBL)
- Set work zero (example): `G92 X0 Y0 Z0`
- Spindle on (clockwise): `M3 S{speed}` (e.g., `M3 S10000`)
- Spindle off: `M5`

## Calibrating Steps-per-mm (accurate positioning)
1. From GRBL settings you will see `$100`, `$101`, `$102` (steps/mm for X, Y, Z). Record the current value (call it S_current).
2. Command the machine to move a known distance D_cmd (e.g., 100 mm) and measure the actual distance moved D_act.
3. Compute corrected steps: S_new = S_current * (D_cmd / D_act).
	- Example: commanded 100 mm, actual 99.2 mm, S_current = 800 → S_new = 800 * (100 / 99.2) ≈ 806.45
4. Apply new value in GRBL: e.g., `$100=806.45` and save settings with `$$` view or use GRBL save mechanism.

Always run small test moves and keep a dial caliper for precise measurement.

## Adding images to this repository and referencing them in the README
1. Create an images directory at the project root (recommended): `images/`.
2. Put diagrams or screenshots there (prefer SVG for vector diagrams, PNG for raster screenshots).
3. Commit images to git (small images OK). For very large files (>100 MB) use Git LFS.

Example git workflow:
```bash
mkdir -p images
cp /path/to/diagram.svg images/diagram.svg
git add images/diagram.svg README.md
git commit -m "Add diagram and README details"
git push
```

Markdown examples (relative paths):
- Standard image (keeps native size):

```markdown
![Top view diagram](images/diagram.svg)
```

- Constrain width using HTML (GitHub renders HTML in Markdown):

```html
<img src="images/diagram.svg" width="600" alt="Top view diagram">
```

- Link to the raw image file (useful for external tools):

```markdown
[Open raw diagram](images/diagram.svg)
```

Notes about formats and sizes:
- Use SVG for line diagrams and schematics because they scale without quality loss (and render on GitHub).
- Use PNG for photos or screenshots. Optimize PNGs to reduce repo size.
- If you must store large binary assets (videos, big CAD files), enable Git LFS and track those file types.

## Where I changed things
- I expanded this `README.md` with details about workflows, calibration, UGS usage, and image instructions.

If you want, I can now:
- make the script batch-convert the whole `Images/` folder, or
- add a small preset config file for your CNC dimensions and GRBL settings.

For quick reference, open [README.md](README.md) to view the updated content.