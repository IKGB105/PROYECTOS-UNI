#!/usr/bin/env python3
from PIL import Image
import sys

WIDTH = 640
HEIGHT = 480


def main() -> int:
    if len(sys.argv) != 3:
        print("Uso: python3 png_to_hex_rgb888.py entrada.png salida.hex")
        return 1

    in_path = sys.argv[1]
    out_path = sys.argv[2]

    img = Image.open(in_path).convert("RGB").resize((WIDTH, HEIGHT), Image.Resampling.LANCZOS)

    with open(out_path, "w", encoding="utf-8") as f:
        for y in range(HEIGHT):
            for x in range(WIDTH):
                r8, g8, b8 = img.getpixel((x, y))
                pix = (r8 << 16) | (g8 << 8) | b8
                f.write(f"{pix:06x}\n")

    print(f"OK: {out_path} generado ({WIDTH}x{HEIGHT}, RGB888)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
