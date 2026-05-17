/*
 * ESP.IoT.Display — ioBroker bridge
 *
 * Pushes ioBroker state values to display elements over the REST API.
 * Paste this into a JavaScript script in the ioBroker Script Engine adapter.
 *
 * Setup:
 *   1. Set ESP32_IP to your device's IP address.
 *   2. Create the target elements in the device Web UI first (or via the API).
 *   3. Edit the MAPPINGS list: one entry per state -> element pair.
 */

const ESP32_IP = '192.168.1.42';

// Each mapping pushes one ioBroker state to one display element.
//   stateId : the ioBroker object ID to watch
//   element : the display element name (text or bar)
//   format  : turns the raw value into what the element shows
//             - text element -> return a string
//             - bar element  -> return a number 0.0 .. 1.0
const MAPPINGS = [
    {
        stateId: 'javascript.0.example.temperature',
        element: 'temp',
        format: (v) => parseFloat(v).toFixed(1) + ' °C',
    },
    {
        stateId: 'javascript.0.example.battery',
        element: 'battery',
        format: (v) => Math.max(0, Math.min(1, parseFloat(v) / 100)),
    },
];

function pushValue(element, value) {
    const url = 'http://' + ESP32_IP + '/api/value/' + encodeURIComponent(element);
    httpPost(url, JSON.stringify({ value: value }),
        { headers: { 'Content-Type': 'application/json' } },
        (err) => {
            if (err) log('ESP.IoT.Display: ' + element + ' failed: ' + err, 'warn');
        });
}

for (const m of MAPPINGS) {
    on({ id: m.stateId, change: 'any' }, (obj) => {
        pushValue(m.element, m.format(obj.state.val));
    });
}

log('ESP.IoT.Display bridge active — ' + MAPPINGS.length + ' mapping(s)');
