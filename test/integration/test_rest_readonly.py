"""Read-only REST tests. Safe against any board including the production reference."""
import requests

REQUIRED_INFO_KEYS = {"version", "buildDate", "board", "width", "height", "displayDriver", "bufferSize"}
REQUIRED_SYSTEM_ELEMENTS = {"sys_ip", "sys_rssi", "sys_uptime", "sys_datetime", "sys_wifi"}


def test_get_info_returns_metadata(base_url):
    r = requests.get(f"{base_url}/api/info", timeout=5)
    assert r.status_code == 200
    info = r.json()
    missing = REQUIRED_INFO_KEYS - set(info)
    assert not missing, f"missing keys: {missing}"
    assert info["bufferSize"] == info["width"] * info["height"] // 8


def test_get_elements_returns_array(base_url):
    r = requests.get(f"{base_url}/api/elements", timeout=5)
    assert r.status_code == 200
    elements = r.json()
    assert isinstance(elements, list)
    names = {e["name"] for e in elements}
    missing_sys = REQUIRED_SYSTEM_ELEMENTS - names
    assert not missing_sys, f"missing system elements: {missing_sys}"


def test_get_display_returns_correct_buffer_size(base_url):
    info = requests.get(f"{base_url}/api/info", timeout=5).json()
    expected_size = info["bufferSize"]
    r = requests.get(f"{base_url}/api/display", timeout=5)
    assert r.status_code == 200
    assert r.headers["Content-Type"] == "application/octet-stream"
    assert len(r.content) == expected_size


def test_unknown_endpoint_returns_404(base_url):
    r = requests.get(f"{base_url}/api/does-not-exist", timeout=5)
    assert r.status_code == 404


def test_options_returns_cors_headers(base_url):
    r = requests.options(f"{base_url}/api/elements", timeout=5)
    assert r.status_code in (200, 204)
    assert "Access-Control-Allow-Origin" in r.headers
    assert r.headers["Access-Control-Allow-Origin"] == "*"


def test_get_root_serves_html(base_url):
    r = requests.get(f"{base_url}/", timeout=5)
    assert r.status_code == 200
    assert "text/html" in r.headers["Content-Type"]
    assert r.headers.get("Content-Encoding") == "gzip"
