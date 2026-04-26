#!/usr/bin/env python3
"""Upload the demo configuration to a dev board for screenshot purposes.

Refuses to run against the production reference at 192.168.178.88.
"""
import argparse
import json
import sys
from pathlib import Path

import requests

PROD_HOSTS = {"192.168.178.88"}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", required=True)
    ap.add_argument("--config", required=True, type=Path)
    args = ap.parse_args()

    if args.host in PROD_HOSTS:
        print(f"REFUSED: {args.host} is a protected production host.", file=sys.stderr)
        return 2

    payload = json.loads(args.config.read_text(encoding="utf-8"))
    r = requests.post(f"http://{args.host}/api/import", json=payload, timeout=10)
    r.raise_for_status()
    print(f"Imported {len(payload)} elements: {r.json()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
