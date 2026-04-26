# Security Policy

## Supported Versions

| Version | Supported          |
| ------- | ------------------ |
| 1.x.x   | :white_check_mark: |
| < 1.0   | :x:                |

## Reporting a Vulnerability

If you find a security issue (e.g. an unauthenticated API endpoint that
allows unintended modification, or a remote-code-execution vector), please
**do not** open a public issue. Instead, open a GitHub Security Advisory:
<https://github.com/Eistee82/ESP.IoT.Display/security/advisories/new>.

## Known Security Limitations

This project is intended for use on **trusted local networks**. By design:

- The web interface and REST API have **no authentication**.
- The WebSocket endpoint accepts any connecting client.
- HTTP is unencrypted (no TLS).
- The captive-portal AP during first-boot is open (no WPA).

Do not expose your ESP32's HTTP port to the public internet without
fronting it with a reverse proxy that adds authentication and TLS.

This trade-off is intentional: the target audience is hobbyists and makers
on home networks, where simplicity beats hardening.
