#!/usr/bin/env python3
"""Capture Web UI screenshots for the documentation.

Requires Playwright:
    pip install playwright && playwright install chromium

Load the demo configuration first (scripts/load_demo.py) so the screenshots
show a populated display.

Usage:
    python capture_webui.py --host <DEV_IP> --out docs/img/webui/

Produces:
    01-overview.png        full page, nothing selected
    02-element-editor.png  full page, an element selected (property form + canvas selection)
    03-api-tester.png      the built-in API tester block
    04-canvas-preview.png  the live preview canvas
"""
import argparse
import sys
from pathlib import Path

from playwright.sync_api import sync_playwright


def capture(host: str, out: Path) -> int:
    out.mkdir(parents=True, exist_ok=True)
    with sync_playwright() as p:
        browser = p.chromium.launch()
        ctx = browser.new_context(viewport={"width": 1280, "height": 900})
        page = ctx.new_page()
        page.goto(f"http://{host}/", wait_until="domcontentloaded", timeout=20000)
        page.wait_for_selector("#cv")
        page.wait_for_timeout(1500)  # let the first /api/display poll arrive

        # 01 - Overview, nothing selected
        page.screenshot(path=str(out / "01-overview.png"), full_page=True)

        # Select an element so the property form and the element-specific API
        # tester are populated. Prefer a user element, fall back to the first.
        selected = False
        for value in ("demo_temp_value", "demo_battery_bar"):
            try:
                page.select_option("#elSelect", value=value)
                selected = True
                break
            except Exception:
                continue
        if not selected:
            try:
                page.select_option("#elSelect", index=1)
            except Exception:
                pass
        page.wait_for_timeout(900)

        # 02 - Element selected: property form + red selection box on the canvas
        page.screenshot(path=str(out / "02-element-editor.png"), full_page=True)

        # 03 - Built-in API tester (clip of the #apiSection block)
        api = page.locator("#apiSection")
        if api.count() > 0:
            api.screenshot(path=str(out / "03-api-tester.png"))

        # 04 - Live preview canvas (clip of the canvas)
        canvas = page.locator("#cv")
        if canvas.count() > 0:
            canvas.screenshot(path=str(out / "04-canvas-preview.png"))

        browser.close()
    print(f"Wrote screenshots to {out}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", required=True)
    ap.add_argument("--out", required=True, type=Path)
    args = ap.parse_args()
    return capture(args.host, args.out)


if __name__ == "__main__":
    sys.exit(main())
