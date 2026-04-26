#!/usr/bin/env python3
"""Capture WebUI screenshots for documentation.

Requires Playwright:
    pip install playwright && playwright install chromium

Usage:
    python capture_webui.py --host <DEV_IP> --out docs/img/webui/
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
        page.goto(f"http://{host}/", wait_until="domcontentloaded", timeout=15000)
        page.wait_for_timeout(800)

        # 01 — Overview
        page.screenshot(path=str(out / "01-overview.png"), full_page=True)

        # 02 — Add dialog (try multiple selectors for the Add button)
        for sel in [
            "button:has-text('Add')", "button:has-text('Hinzufügen')",
            "button:has-text('+')", "#add-btn", "[data-action='add']",
            "button.add", ".btn-add",
        ]:
            btn = page.locator(sel).first
            if btn.count() > 0:
                try:
                    btn.click(timeout=2000)
                    page.wait_for_timeout(400)
                    page.screenshot(path=str(out / "02-add-dialog.png"), full_page=True)
                    page.keyboard.press("Escape")
                    page.wait_for_timeout(200)
                except Exception:
                    pass
                break

        # 03 — Click first element row to open editor
        for sel in [".element-row", ".element-item", "li.element", "tr.element", ".elem"]:
            row = page.locator(sel).first
            if row.count() > 0:
                try:
                    row.click(timeout=2000)
                    page.wait_for_timeout(400)
                    page.screenshot(path=str(out / "03-element-editor.png"), full_page=True)
                except Exception:
                    pass
                break

        # 04 — Canvas zoom (clip of the preview canvas)
        canvas = page.locator("#cv, #preview, canvas").first
        if canvas.count() > 0:
            try:
                canvas.screenshot(path=str(out / "04-canvas-preview.png"))
            except Exception:
                pass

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
