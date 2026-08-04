#!/usr/bin/env python3
"""Convert SVG vector paths into GRBL-friendly G-code.

This script is intended for vector art and engravings exported as SVG.
It samples paths into line segments, flips the SVG Y axis into CNC space,
and writes a simple G-code program compatible with GRBL.
"""

from __future__ import annotations

import argparse
import math
import re
from pathlib import Path

from svgpathtools import svg2paths2
from typing import Optional


LENGTH_RE = re.compile(r"^\s*([+-]?(?:\d+(?:\.\d*)?|\.\d+))(mm|cm|in|px)?\s*$", re.IGNORECASE)


def parse_length(value: str | None) -> float | None:
    if value is None:
        return None
    match = LENGTH_RE.match(value)
    if not match:
        return None
    number = float(match.group(1))
    unit = (match.group(2) or "px").lower()
    if unit == "mm":
        return number
    if unit == "cm":
        return number * 10.0
    if unit == "in":
        return number * 25.4
    if unit == "px":
        return number * 25.4 / 96.0
    return None


def parse_viewbox(value: str | None) -> tuple[float, float, float, float] | None:
    if not value:
        return None
    parts = [part for part in re.split(r"[\s,]+", value.strip()) if part]
    if len(parts) != 4:
        return None
    try:
        return tuple(float(part) for part in parts)  # type: ignore[return-value]
    except ValueError:
        return None


def units_to_mm_scale(svg_attributes: dict[str, str]) -> float:
    width_mm = parse_length(svg_attributes.get("width"))
    viewbox = parse_viewbox(svg_attributes.get("viewBox") or svg_attributes.get("viewbox"))
    if width_mm is not None and viewbox is not None and viewbox[2] != 0:
        return width_mm / viewbox[2]

    height_mm = parse_length(svg_attributes.get("height"))
    if height_mm is not None and viewbox is not None and viewbox[3] != 0:
        return height_mm / viewbox[3]

    return 1.0


def path_bounds(paths) -> tuple[float, float, float, float]:
    min_x = math.inf
    max_x = -math.inf
    min_y = math.inf
    max_y = -math.inf
    for path in paths:
        xmin, xmax, ymin, ymax = path.bbox()
        min_x = min(min_x, xmin)
        max_x = max(max_x, xmax)
        min_y = min(min_y, ymin)
        max_y = max(max_y, ymax)
    if not math.isfinite(min_x):
        raise ValueError("No se encontraron rutas SVG para convertir.")
    return min_x, max_x, min_y, max_y


def unique_points(points, tolerance: float = 1e-9):
    previous = None
    for point in points:
        if previous is None or abs(point.real - previous.real) > tolerance or abs(point.imag - previous.imag) > tolerance:
            yield point
            previous = point


def sample_path(path, max_segment_length_units: float):
    length = path.length(error=1e-4)
    if length <= 1e-9:
        return [path.start]

    steps = max(2, int(math.ceil(length / max_segment_length_units))) if max_segment_length_units > 0 else 100
    points = []
    for index in range(steps + 1):
        position = index / steps
        try:
            points.append(path.point(position))
        except RuntimeError:
            if index == 0:
                points.append(path.start)
            elif index == steps:
                points.append(path.end)
    return points


def normalize_paths(paths, scale_mm_per_unit: float, target_width_mm: float | None, target_height_mm: float | None):
    min_x, max_x, min_y, max_y = path_bounds(paths)
    source_width_mm = (max_x - min_x) * scale_mm_per_unit
    source_height_mm = (max_y - min_y) * scale_mm_per_unit

    scale_factor = 1.0
    if target_width_mm is not None and source_width_mm > 0:
        scale_factor = target_width_mm / source_width_mm
    if target_height_mm is not None and source_height_mm > 0:
        height_scale = target_height_mm / source_height_mm
        scale_factor = height_scale if target_width_mm is None else min(scale_factor, height_scale)

    final_scale = scale_mm_per_unit * scale_factor
    return min_x, max_x, min_y, max_y, final_scale


def format_point(x_mm: float, y_mm: float) -> str:
    return f"X{x_mm:.4f} Y{y_mm:.4f}"


def convert_svg_to_gcode(
    input_svg: Path,
    output_gcode: Path,
    *,
    cut_depth_mm: float,
    safe_z_mm: float,
    feed_rate: float,
    plunge_rate: float,
    max_segment_length_mm: float,
    tool_diameter_mm: Optional[float],
    target_width_mm: Optional[float],
    target_height_mm: Optional[float],
    scale: float = 1.0,
    spindle_speed: int,
    invert_z: bool = False,
    max_positive_z: Optional[float] = None,
) -> None:
    paths, _, svg_attributes = svg2paths2(str(input_svg))
    scale_mm_per_unit = units_to_mm_scale(svg_attributes)
    min_x, max_x, min_y, max_y, final_scale = normalize_paths(
        paths,
        scale_mm_per_unit,
        target_width_mm,
        target_height_mm,
    )
    final_scale *= float(scale)
    max_segment_length_units = max_segment_length_mm / final_scale if final_scale > 0 else max_segment_length_mm

    def machine_z(logical_z: float) -> tuple[float, bool]:
        """Convert a logical Z (positive = up) into machine Z and optionally clamp.

        Returns (z_value, was_clamped).
        """
        z = -logical_z if invert_z else logical_z
        clamped = False
        if (max_positive_z is not None) and (z > max_positive_z):
            z = float(max_positive_z)
            clamped = True
        return z, clamped


    lines = [
        f"; Generated from {input_svg.name} by svg_to_gcode.py",
        f"; source-scale-mm-per-unit: {scale_mm_per_unit:.6f}",
        f"; final-scale-mm-per-unit: {final_scale:.6f}",
        f"; bounds-units: xmin={min_x:.4f} xmax={max_x:.4f} ymin={min_y:.4f} ymax={max_y:.4f}",
    ]
    if tool_diameter_mm is not None:
        lines.append(f"; tool-diameter-mm: {tool_diameter_mm:.4f}")
    lines.extend([
        "G21",
        "G90",
        "G94",
        "G17",
    ])
    z_val, z_clamped = machine_z(safe_z_mm)
    lines.append(f"G0 Z{z_val:.4f}")
    if z_clamped:
        lines.append(f"; NOTE: safe Z clamped to {z_val:.4f} by max_positive_z={max_positive_z}")
    if spindle_speed > 0:
        lines.append(f"M3 S{spindle_speed}")

    for path in paths:
        for subpath in getattr(path, "continuous_subpaths", lambda: [path])():
            points = list(unique_points(sample_path(subpath, max_segment_length_units)))
            if not points:
                continue

            start = points[0]
            start_x_mm = (start.real - min_x) * final_scale
            start_y_mm = (max_y - start.imag) * final_scale
            lines.append(f"G0 {format_point(start_x_mm, start_y_mm)}")

            plunge_z, plunge_clamped = machine_z(cut_depth_mm)
            lines.append(f"G1 Z{plunge_z:.4f} F{plunge_rate:.2f}")
            if plunge_clamped:
                lines.append(f"; NOTE: cut Z clamped to {plunge_z:.4f} by max_positive_z={max_positive_z}")

            for point in points[1:]:
                x_mm = (point.real - min_x) * final_scale
                y_mm = (max_y - point.imag) * final_scale
                lines.append(f"G1 {format_point(x_mm, y_mm)} F{feed_rate:.2f}")

            retract_z, retract_clamped = machine_z(safe_z_mm)
            lines.append(f"G0 Z{retract_z:.4f}")
            if retract_clamped:
                lines.append(f"; NOTE: retract Z clamped to {retract_z:.4f} by max_positive_z={max_positive_z}")

    if spindle_speed > 0:
        lines.append("M5")
    lines.append("M2")

    output_gcode.write_text("\n".join(lines) + "\n", encoding="utf-8")


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Convert SVG vector paths to GRBL-compatible G-code.",
    )
    parser.add_argument("input_svg", type=Path, help="SVG file to convert")
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        help="Output G-code file (.nc/.gcode). Defaults to the same name as the input.",
    )
    parser.add_argument("--cut-depth", type=float, default=-0.5, help="Cut depth in mm (default: -0.5)")
    parser.add_argument("--safe-z", type=float, default=5.0, help="Safe travel height in mm (default: 5.0)")
    parser.add_argument("--feed", type=float, default=800.0, help="Cutting feed rate in mm/min (default: 800)")
    parser.add_argument("--plunge-feed", type=float, default=200.0, help="Plunge feed rate in mm/min (default: 200)")
    parser.add_argument(
        "--max-segment-mm",
        type=float,
        default=0.25,
        help="Maximum segment length used to flatten curves (default: 0.25 mm)",
    )
    parser.add_argument("--tool-diameter", type=float, default=None, help="Tool diameter in mm (metadata only)")
    parser.add_argument("--width-mm", type=float, default=None, help="Scale the drawing to this width in mm")
    parser.add_argument("--height-mm", type=float, default=None, help="Scale the drawing to this height in mm")
    parser.add_argument("--spindle-speed", type=int, default=0, help="Optional spindle speed for M3 S... (default: 0)")
    parser.add_argument("--invert-z", action="store_true", help="Emit Z values inverted (machine where Z+ = down)")
    parser.add_argument("--max-positive-z", type=float, default=None, help="Max positive Z machine coordinate when --invert-z set (e.g., 1)")
    parser.add_argument("--scale", type=float, default=1.0, help="Scale multiplier to apply to final size (e.g., 10 to make 10x larger)")
    return parser


def main() -> None:
    parser = build_parser()
    args = parser.parse_args()

    if not args.input_svg.exists():
        raise SystemExit(f"El archivo no existe: {args.input_svg}")

    output = args.output or args.input_svg.with_suffix(".nc")
    convert_svg_to_gcode(
        args.input_svg,
        output,
        cut_depth_mm=args.cut_depth,
        safe_z_mm=args.safe_z,
        feed_rate=args.feed,
        plunge_rate=args.plunge_feed,
        max_segment_length_mm=args.max_segment_mm,
        tool_diameter_mm=args.tool_diameter,
        target_width_mm=args.width_mm,
        target_height_mm=args.height_mm,
        spindle_speed=args.spindle_speed,
        invert_z=args.invert_z,
        max_positive_z=args.max_positive_z,
        scale=args.scale,
    )
    print(f"G-code escrito en: {output}")


if __name__ == "__main__":
    main()