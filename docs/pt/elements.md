# Referência de Elementos

[← Voltar ao manual em português](README.md)

## Índice

1. [Propriedades comuns](#1-propriedades-comuns)
2. [Elemento text](#2-elemento-text)
3. [Elemento bar](#3-elemento-bar)
4. [Elemento rect](#4-elemento-rect)
5. [Elemento line](#5-elemento-line)
6. [Elemento wifi_icon](#6-elemento-wifi_icon)
7. [Elementos de sistema](#7-elementos-de-sistema)

---

## 1. Propriedades comuns

Estas propriedades estão presentes em todos os elementos, independentemente do
tipo:

| Propriedade | Tipo | Predefinição | Descrição |
|---|---|---|---|
| `name` | string | — (obrigatório) | Identificador único. Utilizado como segmento de URL nas chamadas REST. |
| `type` | string | — (obrigatório) | Um dos seguintes: `text`, `bar`, `rect`, `line`, `wifi_icon`. |
| `x` | integer | `0` | Extremidade esquerda do elemento em píxeis do ecrã. A origem (0, 0) é o canto superior esquerdo. |
| `y` | integer | `0` | Extremidade superior do elemento em píxeis do ecrã. |
| `visible` | boolean | `true` | Quando `false`, o elemento ocupa a sua posição mas não é renderizado. |
| `isSystem` | boolean | `false` | Definido como `true` para elementos geridos pelo sistema (`sys_*`). Os elementos de sistema são recriados automaticamente no arranque se estiverem em falta. |

Os nomes dos elementos são sensíveis a maiúsculas/minúsculas e devem ser únicos
em toda a lista de elementos. Os nomes que começam com `sys_` são reservados
para elementos de sistema.

---

## 2. Elemento `text`

Renderiza uma string UTF-8 no ecrã utilizando um de cinco tipos de letra bitmap
monocromáticos integrados do U8g2.

### Propriedades

| Propriedade | Tipo | Predefinição | Descrição |
|---|---|---|---|
| `fontSize` | string | `"small"` | Identificador do tamanho de letra. Consulte a tabela abaixo. |
| `value` | string | `""` | A cadeia de texto a apresentar. |
| `format` | string | (ausente) | Modelo de formato strftime. Utilizado por `sys_datetime` para renderizar a data/hora actual. Não tem efeito em elementos de texto de utilizador (defina `value` directamente). |
| `align` | string | `"left"` | Alinhamento do texto: `"left"`, `"center"` ou `"right"`. O alinhamento é relativo à posição x do elemento. |

### Tamanhos de letra

Cada `fontSize` selecciona um tipo de letra bitmap U8g2 fixo incorporado no
firmware:

| `fontSize` | Tipo de letra U8g2 | Tamanho de célula | Utilização típica |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | Linhas de estado densas, etiquetas |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | Predefinição; cabe em ~6 linhas num ecrã de 64 px |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | Valores legíveis |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | Leituras em destaque |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px de altura | Valor único grande (ex.: temperatura) |

Os tipos de letra `tiny`–`large` têm largura fixa — o nome codifica o tamanho
da célula em píxeis; `xlarge` utiliza o tipo de letra de apresentação
`logisoso32` de grande dimensão.

### Exemplo JSON

```json
{
  "name": "temp",
  "type": "text",
  "x": 0,
  "y": 48,
  "visible": true,
  "isSystem": false,
  "fontSize": "large",
  "value": "22.4 °C",
  "align": "left"
}
```

### Exemplo de formato sys_datetime

```json
{
  "name": "sys_datetime",
  "type": "text",
  "x": 0,
  "y": 36,
  "visible": true,
  "isSystem": true,
  "fontSize": "small",
  "value": "NTP...",
  "format": "%H:%M %d.%m.",
  "align": "left"
}
```

---

## 3. Elemento `bar`

Renderiza uma barra de progresso rectangular que se preenche de uma extremidade
para a outra com base num valor float normalizado.

### Propriedades

| Propriedade | Tipo | Predefinição | Descrição |
|---|---|---|---|
| `width` | integer | `20` | Largura total da barra em píxeis. |
| `height` | integer | `8` | Altura total da barra em píxeis. |
| `direction` | string | `"horizontal"` | Direcção de preenchimento: `"horizontal"` (da esquerda para a direita) ou `"vertical"` (de baixo para cima). |
| `value` | float | `0.0` | Nível de preenchimento, limitado ao intervalo `[0.0, 1.0]`. `0.0` = vazio, `1.0` = completamente preenchido. |

O contorno da barra é sempre desenhado; o preenchimento é proporcional a
`value`.

### Exemplo JSON

```json
{
  "name": "cpu_load",
  "type": "bar",
  "x": 10,
  "y": 55,
  "visible": true,
  "isSystem": false,
  "width": 108,
  "height": 6,
  "direction": "horizontal",
  "value": 0.42
}
```

---

## 4. Elemento `rect`

Renderiza um rectângulo preenchido ou com contorno, opcionalmente com cantos
arredondados.

### Propriedades

| Propriedade | Tipo | Predefinição | Descrição |
|---|---|---|---|
| `width` | integer | `20` | Largura do rectângulo em píxeis. |
| `height` | integer | `10` | Altura do rectângulo em píxeis. |
| `filled` | boolean | `false` | Quando `true`, o interior do rectângulo é preenchido com píxeis brancos. Quando `false`, apenas o contorno é desenhado. |
| `radius` | integer | `0` | Raio dos cantos em píxeis. `0` = cantos quadrados. Valores superiores a metade da dimensão mais curta são limitados pelo U8g2. |

### Exemplo JSON

```json
{
  "name": "border",
  "type": "rect",
  "x": 0,
  "y": 0,
  "visible": true,
  "isSystem": false,
  "width": 128,
  "height": 64,
  "filled": false,
  "radius": 4
}
```

---

## 5. Elemento `line`

Renderiza uma linha horizontal ou vertical de comprimento fixo.

### Propriedades

| Propriedade | Tipo | Predefinição | Descrição |
|---|---|---|---|
| `length` | integer | `20` | Comprimento da linha em píxeis. |
| `direction` | string | `"horizontal"` | Orientação: `"horizontal"` (estende-se para a direita a partir de x,y) ou `"vertical"` (estende-se para baixo a partir de x,y). |

A linha é desenhada a partir de (x, y) na direcção especificada. Tem sempre 1
píxel de largura (a largura mínima de linha do U8g2).

### Exemplo JSON

```json
{
  "name": "divider",
  "type": "line",
  "x": 0,
  "y": 46,
  "visible": true,
  "isSystem": false,
  "length": 128,
  "direction": "horizontal"
}
```

---

## 6. Elemento `wifi_icon`

Renderiza um glifo de intensidade de sinal WiFi cujo número de barras é
seleccionado automaticamente com base no valor RSSI actual. O elemento é
utilizado principalmente pelo elemento de sistema `sys_wifi`, mas pode também
ser colocado manualmente.

### Propriedades

| Propriedade | Tipo | Predefinição | Descrição |
|---|---|---|---|
| `width` | integer | `14` | Largura da caixa delimitadora do glifo em píxeis. |
| `height` | integer | `12` | Altura da caixa delimitadora do glifo em píxeis. |

### Limiares RSSI

| RSSI | Glifo |
|---|---|
| > −50 dBm | 4 barras (forte) |
| > −65 dBm | 3 barras (médio) |
| > −80 dBm | 2 barras (fraco) |
| ≤ −80 dBm | 1 barra (muito fraco / desligado) |

O glifo é desenhado pelo motor de ecrã do firmware usando o RSSI em tempo real
no momento de renderização; o elemento em si não armazena nenhum valor RSSI.

### Exemplo JSON

```json
{
  "name": "sys_wifi",
  "type": "wifi_icon",
  "x": 114,
  "y": 0,
  "visible": true,
  "isSystem": true,
  "width": 14,
  "height": 12
}
```

---

## 7. Elementos de sistema

Os elementos de sistema são criados automaticamente no primeiro arranque por
`ConfigManager::createDefaults()` e garantidos em cada arranque subsequente por
`ensureSystemElements()`. As suas posições e propriedades predefinidas:

| Nome | Tipo | x | y | Letra | Valor predefinido | Notas |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | Actualizado para o IP do dispositivo ao ligar ao WiFi |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | Actualizado com leitura RSSI em tempo real |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | Tempo decorrido desde o último arranque |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | Data/hora via NTP; formato `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | Canto superior direito; 14×12 px; glifo RSSI automático |

Para detalhes completos do comportamento, consulte [Interface Web — Elementos de sistema](webui.md#7-elementos-de-sistema).

É possível reposicionar ou ocultar qualquer elemento de sistema via
`PUT /api/elements/<name>` sem afectar as suas actualizações automáticas de
valor. Por exemplo, para mover `sys_ip` para a parte inferior do ecrã:

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
