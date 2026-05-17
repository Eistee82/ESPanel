"""pytest fixtures and safety guards.

CRITICAL: Tests marked `destructive` must NEVER run against the production
reference at 192.168.178.88. The fixture below enforces this at session start.
"""
import os
import pytest

PROD_HOSTS = {"192.168.178.88"}

def pytest_configure(config):
    config.addinivalue_line(
        "markers",
        "destructive: tests that modify state on the device. NEVER run against PROD_HOSTS."
    )

def pytest_collection_modifyitems(config, items):
    host = os.environ.get("ESP32_HOST", "")
    if host in PROD_HOSTS:
        for item in items:
            if "destructive" in item.keywords:
                pytest.exit(
                    f"REFUSED: ESP32_HOST={host} is a production host. "
                    f"Test '{item.nodeid}' is marked destructive. "
                    f"Use a different host or run with `-m 'not destructive'`.",
                    returncode=2,
                )

@pytest.fixture(scope="session")
def host():
    h = os.environ.get("ESP32_HOST")
    if not h:
        pytest.skip("ESP32_HOST environment variable not set")
    return h

@pytest.fixture(scope="session")
def base_url(host):
    return f"http://{host}"

@pytest.fixture(scope="session")
def ws_url(host):
    return f"ws://{host}/ws"
