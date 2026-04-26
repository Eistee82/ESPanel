"""Destructive REST tests — modify state on the device.

NEVER run against 192.168.178.88. conftest.py enforces this.
"""
import json
import time
import pytest
import requests

pytestmark = pytest.mark.destructive

TEST_ELEMENT_NAME = "pytest_temp_elem"


@pytest.fixture(autouse=True)
def cleanup(base_url):
    """Make sure our test element is removed before each test."""
    requests.delete(f"{base_url}/api/elements/{TEST_ELEMENT_NAME}", timeout=5)
    yield
    requests.delete(f"{base_url}/api/elements/{TEST_ELEMENT_NAME}", timeout=5)


def test_create_text_element(base_url):
    payload = {
        "name": TEST_ELEMENT_NAME,
        "type": "text",
        "x": 0, "y": 50,
        "fontSize": "small",
        "value": "hello",
    }
    r = requests.post(f"{base_url}/api/elements", json=payload, timeout=5)
    assert r.status_code == 201
    body = r.json()
    assert body["name"] == TEST_ELEMENT_NAME


def test_create_duplicate_returns_409(base_url):
    payload = {"name": TEST_ELEMENT_NAME, "type": "text", "x": 0, "y": 0, "value": "a"}
    r1 = requests.post(f"{base_url}/api/elements", json=payload, timeout=5)
    assert r1.status_code == 201
    r2 = requests.post(f"{base_url}/api/elements", json=payload, timeout=5)
    assert r2.status_code == 409


def test_update_value(base_url):
    requests.post(f"{base_url}/api/elements", json={
        "name": TEST_ELEMENT_NAME, "type": "text", "x": 0, "y": 0, "value": "old"
    }, timeout=5)
    r = requests.post(f"{base_url}/api/value/{TEST_ELEMENT_NAME}",
                      json={"value": "new"}, timeout=5)
    assert r.status_code == 200
    elements = requests.get(f"{base_url}/api/elements").json()
    el = next(e for e in elements if e["name"] == TEST_ELEMENT_NAME)
    assert el["value"] == "new"


def test_delete_element(base_url):
    requests.post(f"{base_url}/api/elements", json={
        "name": TEST_ELEMENT_NAME, "type": "text", "x": 0, "y": 0, "value": "x"
    }, timeout=5)
    r = requests.delete(f"{base_url}/api/elements/{TEST_ELEMENT_NAME}", timeout=5)
    assert r.status_code == 200


def test_import_replaces_all_user_elements(base_url):
    """Import replaces user elements but keeps system elements."""
    payload = [
        {"name": "imp_a", "type": "text", "x": 0, "y": 0, "value": "A"},
        {"name": "imp_b", "type": "bar",  "x": 0, "y": 50, "width": 100, "height": 8, "value": 0.5},
    ]
    r = requests.post(f"{base_url}/api/import", json=payload, timeout=5)
    assert r.status_code == 200

    elements = requests.get(f"{base_url}/api/elements").json()
    names = {e["name"] for e in elements}
    assert "imp_a" in names
    assert "imp_b" in names
    assert "sys_datetime" in names
    assert "sys_wifi" in names

    requests.delete(f"{base_url}/api/elements/imp_a", timeout=5)
    requests.delete(f"{base_url}/api/elements/imp_b", timeout=5)
