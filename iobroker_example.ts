// ioBroker JavaScript - Hoymiles Solar-Leistung auf ESP32 Display
// Sendet bei jeder Aenderung den aktuellen Watt-Wert per HTTP

const ESP32_IP = '192.168.178.88';

on({ id: 'hoymiles.0.4143A01CEDE4.grid.power', change: 'any' }, (obj) => {
    const watts = parseFloat(obj.state.val).toFixed(1);
    const url = 'http://' + ESP32_IP + '/api/value/sol_watt';

    httpPost(url, JSON.stringify({ value: watts + ' W' }), { headers: { 'Content-Type': 'application/json' } }, (err, response) => {
        if (err) log('ESP32 Display Fehler: ' + err, 'warn');
    });
});
