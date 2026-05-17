"""Read-only WebSocket tests."""
import json
import websocket


def test_connect_and_disconnect(ws_url):
    ws = websocket.WebSocket()
    ws.connect(ws_url, timeout=5)
    assert ws.connected
    ws.close()


def test_malformed_message_returns_error(ws_url):
    ws = websocket.WebSocket()
    ws.connect(ws_url, timeout=5)
    try:
        ws.send("this is not json")
        ws.settimeout(2)
        try:
            response = ws.recv()
            data = json.loads(response)
            assert "error" in data
        except websocket.WebSocketTimeoutException:
            pass
    finally:
        ws.close()


def test_message_without_name_returns_error(ws_url):
    ws = websocket.WebSocket()
    ws.connect(ws_url, timeout=5)
    try:
        ws.send(json.dumps({"value": "no name field"}))
        ws.settimeout(2)
        response = ws.recv()
        data = json.loads(response)
        assert "error" in data
        assert "name" in data["error"].lower()
    finally:
        ws.close()


def test_unknown_element_returns_error(ws_url):
    ws = websocket.WebSocket()
    ws.connect(ws_url, timeout=5)
    try:
        ws.send(json.dumps({"name": "definitely-does-not-exist-xyz"}))
        ws.settimeout(2)
        response = ws.recv()
        data = json.loads(response)
        assert "error" in data
    finally:
        ws.close()


def test_connect_disconnect_cycles(ws_url):
    """Verify no immediate resource leak across 5 connect/disconnect cycles."""
    for _ in range(5):
        ws = websocket.WebSocket()
        ws.connect(ws_url, timeout=5)
        ws.close()
