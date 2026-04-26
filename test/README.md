# Tests

Two test suites:

## Native unit tests (Unity, host-side)

Pure logic tests for `element.h` and `api_helpers.h`.
Run with PlatformIO:

```
pio test -e native -v
```

Expected: 18 tests PASS in under one second.
Run automatically in CI.

## Integration tests (pytest, against running ESP32)

Live HTTP/WebSocket tests against an actual board.

```
cd test/integration
python -m venv .venv && source .venv/bin/activate     # or .venv\Scripts\activate on Windows
pip install -r requirements.txt

# Read-only run, safe against any board:
ESP32_HOST=192.168.178.88 pytest -v -m "not destructive"

# Full run, only against a dedicated dev board:
ESP32_HOST=<your-dev-board-ip> pytest -v
```

### Safety

`conftest.py` refuses to run any test marked `@pytest.mark.destructive` if
`ESP32_HOST` matches the production reference (`192.168.178.88`). The
production reference is read-only by project policy.

If you add a new production host, append it to `PROD_HOSTS` in `conftest.py`.
