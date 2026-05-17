# Integration examples

Ready-to-use files for connecting ESP.IoT.Display to home-automation platforms.
Each file uses the placeholder device IP `192.168.1.42` — replace it with your
own device's address.

See the full walkthrough in the manual: [Integration guide](../docs/en/integration.md).

| Folder | File | Platform |
|---|---|---|
| `iobroker/` | `display-bridge.js` | ioBroker — paste into a JavaScript script |
| `home-assistant/` | `configuration.yaml`, `automation.yaml` | Home Assistant |
| `node-red/` | `flow.json` | Node-RED — import via the menu → Import |

Before using any example, create the referenced display elements (`temp`,
`battery`, …) in the device Web UI or via the REST API.
