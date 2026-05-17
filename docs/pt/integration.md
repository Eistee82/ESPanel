# Guia de Integração

[← Voltar ao manual em português](README.md)

Ligue o ESP.IoT.Display a um sistema de automação residencial enviando valores
para os elementos do ecrã sempre que um valor de origem muda. Cada integração
assenta em duas ideias:

- **Crie o elemento uma vez** — na Interface Web ou via `POST /api/elements`. O
  elemento mantém a sua posição, tipo de letra e tipo.
- **Envie o valor quando muda** — envie `POST /api/value/<name>` (ou uma
  mensagem WebSocket) com o novo valor. Os elementos de texto aceitam uma string;
  os elementos de barra aceitam um número entre `0.0` e `1.0`.

Os ficheiros prontos a usar para cada plataforma estão no directório
[`examples/`](../../examples/) do repositório.

## Índice

1. [ioBroker](#1-iobroker)
2. [Home Assistant](#2-home-assistant)
3. [Node-RED](#3-node-red)
4. [Notas sobre persistência e frequência de actualização](#4-notas-sobre-persistência-e-frequência-de-actualização)

---

## 1. ioBroker

O ioBroker envia valores de estado para o ecrã a partir de um script JavaScript.

**Pré-requisitos**

- O adaptador **JavaScript** (Script Engine) está instalado.
- Os elementos do ecrã que pretende alimentar já existem — crie-os primeiro na
  Interface Web (por exemplo, um elemento `text` com o nome `temp`).

**Passos**

1. Na interface de administração do ioBroker, abra **Scripts**.
2. Crie um novo script do tipo **JavaScript**.
3. Cole o conteúdo de [`examples/iobroker/display-bridge.js`](../../examples/iobroker/display-bridge.js).
4. Defina `ESP32_IP` com o endereço IP do seu dispositivo.
5. Edite a lista `MAPPINGS` — uma entrada por estado ioBroker → elemento do ecrã.
6. Guarde e inicie o script.

**Exemplo mínimo**

```javascript
const ESP32_IP = '192.168.1.42';

on({ id: 'javascript.0.example.temperature', change: 'any' }, (obj) => {
    const value = parseFloat(obj.state.val).toFixed(1) + ' °C';
    httpPost('http://' + ESP32_IP + '/api/value/temp',
        JSON.stringify({ value: value }),
        { headers: { 'Content-Type': 'application/json' } },
        (err) => { if (err) log('ESP display: ' + err, 'warn'); });
});
```

Para um elemento de barra, envie um número entre `0.0` e `1.0` em vez de uma
string:

```javascript
// bateria 0–100 % → nível de preenchimento 0.0–1.0
const fill = Math.max(0, Math.min(1, percent / 100));
httpPost('http://' + ESP32_IP + '/api/value/battery',
    JSON.stringify({ value: fill }),
    { headers: { 'Content-Type': 'application/json' } });
```

A Interface Web também apresenta uma caixa **ioBroker Blockly Tipp** (no
testador de API integrado) com o HTTP POST exacto para um bloco Blockly.

---

## 2. Home Assistant

O Home Assistant utiliza um `rest_command` para enviar valores e, opcionalmente,
um sensor `rest` para ler as informações do firmware do dispositivo.

**Enviar valores — `configuration.yaml`**

```yaml
rest_command:
  esp_display_set_temp:
    url: "http://192.168.1.42/api/value/temp"
    method: POST
    content_type: "application/json"
    payload: '{"value": "{{ value }}"}'

  esp_display_set_battery:
    url: "http://192.168.1.42/api/value/battery"
    method: POST
    content_type: "application/json"
    payload: '{"value": {{ value }}}'
```

**Ler as informações do firmware como sensor — `configuration.yaml`**

```yaml
sensor:
  - platform: rest
    name: "ESP Display Firmware"
    resource: "http://192.168.1.42/api/info"
    value_template: "{{ value_json.version }}"
    json_attributes:
      - board
      - displayDriver
      - width
      - height
    scan_interval: 3600
```

**Chamar a partir de uma automatização — `automation.yaml`**

```yaml
- alias: "ESP Display — temperatura da sala"
  trigger:
    - platform: state
      entity_id: sensor.living_room_temperature
  action:
    - service: rest_command.esp_display_set_temp
      data:
        value: "{{ states('sensor.living_room_temperature') }} °C"

- alias: "ESP Display — nível da bateria"
  trigger:
    - platform: state
      entity_id: sensor.phone_battery_level
  action:
    - service: rest_command.esp_display_set_battery
      data:
        value: "{{ (states('sensor.phone_battery_level') | float(0)) / 100 }}"
```

Após editar o YAML, recarregue-o a partir de Ferramentas de Programador → YAML,
ou reinicie o Home Assistant.

---

## 3. Node-RED

Um fluxo Node-RED transforma qualquer valor recebido numa chamada
`POST /api/value/<name>`.

**Forma do fluxo**

```
[ trigger ] → [ function: formatar ] → [ http request: POST ]
```

- **Trigger** — um nó `inject` para testes, ou um nó `mqtt in` / sensor em
  produção.
- **Function** — envolve o valor no corpo do pedido:

  ```javascript
  msg.headers = { "Content-Type": "application/json" };
  msg.payload = { value: msg.payload + " °C" };
  return msg;
  ```

- **HTTP request** — método `POST`, URL `http://192.168.1.42/api/value/temp`.

Importe o fluxo pronto a usar de
[`examples/node-red/flow.json`](../../examples/node-red/flow.json) através do
menu do Node-RED → **Import**. Ajuste o endereço IP e o nome do elemento
posteriormente.

Para actualizações de alta frequência, utilize um nó **websocket out** apontado
para `ws://192.168.1.42/ws` e envie `{ "name": "temp", "value": "…" }` em vez
disso.

---

## 4. Notas sobre persistência e frequência de actualização

- **Persistência** — `POST /api/value/<name>` e as actualizações via WebSocket
  alteram o ecrã imediatamente, mas **não** são escritas na flash. Após um
  reinício, o elemento apresenta o último valor *guardado*. Chame
  `POST /api/save` se quiser que os últimos valores enviados sobrevivam a um
  reinício — mas faça-o com moderação, pois a flash tem um orçamento limitado de
  ciclos de escrita.
- **Frequência de actualização** — mantenha os envios de valores a uma taxa
  razoável; alguns por segundo é adequado. Para rajadas mais rápidas que ~10 Hz
  prefira o endpoint WebSocket — consulte
  [Referência da API — WebSocket](api.md#12-websocket).
- **Sem autenticação** — o dispositivo não tem controlo de acesso. Utilize-o
  apenas numa rede local de confiança. Consulte
  [SECURITY.md](../../SECURITY.md).
