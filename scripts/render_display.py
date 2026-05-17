#!/usr/bin/env python3
"""Render the ESP32 display framebuffer from /api/display as a PNG.

The framebuffer is page-oriented (U8g2 layout): 8 pages of WIDTH columns,
each byte = 8 vertical pixels in a column.

Usage:
    python render_display.py --host 192.168.178.88 --out screenshot.png --scale 4
"""
import argparse
import sys
from pathlib import Path

import requests
from PIL import Image, ImageDraw

BG = (32, 38, 48)
FG = (220, 235, 255)
FRAME_COLOR = (90, 100, 115)
PADDING = 8
CORNER_RADIUS = 6


def fetch_info(host: str) -> dict:
    r = requests.get(f"http://{host}/api/info", timeout=5)
    r.raise_for_status()
    return r.json()


def fetch_display(host: str) -> bytes:
    r = requests.get(f"http://{host}/api/display", timeout=5)
    r.raise_for_status()
    return r.content


def render(buf: bytes, w: int, h: int, scale: int, frame: bool) -> Image.Image:
    pad = PADDING if frame else 0
    img = Image.new("RGB", (w * scale + pad * 2, h * scale + pad * 2),
                    FRAME_COLOR if frame else BG)
    if frame:
        d = ImageDraw.Draw(img)
        d.rounded_rectangle(
            (pad, pad, img.size[0] - pad, img.size[1] - pad),
            radius=CORNER_RADIUS,
            fill=BG,
        )

    pages = h // 8
    for page in range(pages):
        for col in range(w):
            byte = buf[page * w + col]
            for bit in range(8):
                if byte & (1 << bit):
                    px = pad + col * scale
                    py = pad + (page * 8 + bit) * scale
                    img.paste(Image.new("RGB", (scale, scale), FG), (px, py))
    return img


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", required=True, help="ESP32 IP or hostname")
    ap.add_argument("--out", required=True, type=Path, help="Output PNG path")
    ap.add_argument("--scale", type=int, default=4, help="Pixel scale factor")
    ap.add_argument("--no-frame", action="store_true", help="Don't draw the OLED frame")
    args = ap.parse_args()

    info = fetch_info(args.host)
    buf = fetch_display(args.host)
    expected = info["bufferSize"]
    if len(buf) != expected:
        print(f"WARNING: buffer size {len(buf)} != info.bufferSize {expected}", file=sys.stderr)

    img = render(buf, info["width"], info["height"], args.scale, not args.no_frame)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    img.save(args.out)
    print(f"Wrote {args.out} ({img.size[0]}x{img.size[1]})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
