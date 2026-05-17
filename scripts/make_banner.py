#!/usr/bin/env python3
"""Compose a banner image for the README from existing screenshots."""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
WEBUI = ROOT / "docs" / "img" / "webui" / "01-overview.png"
DISP  = ROOT / "docs" / "img" / "display" / "demo-config.png"
OUT   = ROOT / "docs" / "img" / "banner.png"

def main():
    if not WEBUI.exists() or not DISP.exists():
        print(f"Source images missing: {WEBUI.exists()=} {DISP.exists()=}")
        return 1
    webui = Image.open(WEBUI).convert("RGB")
    disp  = Image.open(DISP).convert("RGB")
    banner = Image.new("RGB", (1200, 400), (24, 32, 48))
    webui.thumbnail((720, 400))
    disp.thumbnail((400, 400))
    banner.paste(webui, (40, (400 - webui.height) // 2))
    banner.paste(disp,  (820, (400 - disp.height) // 2))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    banner.save(OUT)
    print(f"Wrote {OUT} ({banner.size})")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
