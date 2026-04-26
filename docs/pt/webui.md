# Guia da Interface Web

[← Voltar ao manual em português](README.md)

## Índice

1. [Abrir a Interface Web](#1-abrir-a-interface-web)
2. [Disposição do ecrã principal](#2-disposição-do-ecrã-principal)
3. [Lista de elementos](#3-lista-de-elementos)
4. [Canvas de pré-visualização em tempo real](#4-canvas-de-pré-visualização-em-tempo-real)
5. [Adicionar um elemento](#5-adicionar-um-elemento)
6. [Editar um elemento](#6-editar-um-elemento)
7. [Resumo dos tipos de elementos](#7-resumo-dos-tipos-de-elementos)
8. [Elementos de sistema](#8-elementos-de-sistema)
9. [Guardar a configuração](#9-guardar-a-configuração)
10. [Importar e exportar](#10-importar-e-exportar)
11. [Actualizações em tempo real via WebSocket](#11-actualizações-em-tempo-real-via-websocket)

---

## 1. Abrir a Interface Web

Após o dispositivo se ligar à sua rede WiFi, o OLED apresenta o endereço IP
atribuído, por exemplo `192.168.1.42`. Abra qualquer navegador web moderno em
qualquer dispositivo na mesma rede e aceda a:

```
http://192.168.1.42/
```

A interface web é carregada a partir da PROGMEM (o próprio firmware), pelo que
está sempre sincronizada com a versão do firmware instalado. Não é necessária
ligação à Internet.

![Web UI overview](../img/webui/01-overview.png)

---

## 2. Disposição do ecrã principal

A página está dividida em quatro áreas:

- **Cabeçalho** — apresenta a versão do firmware (obtida via `GET /api/info`) e
  um indicador de estado da ligação WebSocket ao dispositivo.
- **Canvas de pré-visualização em tempo real** — espelho com precisão ao pixel,
  a 3× de escala, do OLED físico, actualizado em tempo real. O que vê no canvas
  é exactamente o que o hardware está a apresentar nesse momento.
- **Lista de elementos** — tabela com todos os elementos do ecrã. As colunas
  mostram o nome, o tipo, a posição (x, y) e o valor ou estado actual. Clique
  em qualquer linha para seleccionar e editar o elemento correspondente.
- **Botões de acção** — Adicionar (criar novo elemento), Guardar (persistir a
  configuração actual na flash), Exportar (descarregar JSON), Importar (carregar
  JSON) e Eliminar (remover o elemento seleccionado).

---

## 3. Lista de elementos

Cada linha da lista de elementos representa um `DisplayElement`:

| Coluna | Descrição |
|---|---|
| Nome | Cadeia de texto com identificador único (ex.: `temp`, `sys_ip`) |
| Tipo | `text`, `bar`, `rect`, `line` ou `wifi_icon` |
| Posição | Coordenadas x e y em píxeis do ecrã (origem no canto superior esquerdo) |
| Valor / Estado | Valor de texto actual para elementos de texto; nível de preenchimento para barras |

Os **elementos de sistema** (nomes com o prefixo `sys_`) são apresentados com
um ícone de cadeado. Não podem ser eliminados permanentemente — se removidos
via API, são automaticamente recriados no próximo reinício por
`ensureSystemElements()`. Todos os outros elementos pertencem ao utilizador e
podem ser adicionados, editados ou removidos livremente.

---

## 4. Canvas de pré-visualização em tempo real

O canvas de pré-visualização renderiza o conteúdo do OLED no navegador a 3× de
escala (portanto, um ecrã de 128×64 aparece como um canvas de 384×192 px). O
firmware envia actualizações do framebuffer para o navegador via ligação
WebSocket em `/ws` sempre que o conteúdo do ecrã muda.

Como a cadeia de renderização é idêntica à do hardware, a pré-visualização tem
precisão ao pixel — incluindo métricas de tipo de letra, nível de preenchimento
de barras e sobreposição de elementos. Não existe renderização simulada separada
do dispositivo; a pré-visualização é alimentada por dados em tempo real
provenientes do hardware.

Se a ligação WebSocket cair (reinício do dispositivo, interrupção de rede), o
canvas apresenta uma sobreposição de "desligado" e reconnecta automaticamente.

---

## 5. Adicionar um elemento

1. Clique no botão **Add** na barra de acções.
2. Abre-se uma caixa de diálogo.

   ![Add element dialog](../img/webui/02-add-dialog.png)

3. Preencha os campos obrigatórios:
   - **Name** — cadeia de texto com identificador único. Letras, dígitos,
     hífenes e underscores são opções seguras. O nome é utilizado como segmento
     de URL nas chamadas REST (`/api/elements/<name>`, `/api/value/<name>`).
   - **Type** — seleccione um de `text`, `bar`, `rect`, `line`, `wifi_icon`.
   - **X / Y** — canto superior esquerdo do elemento em píxeis do ecrã.
     (0, 0) é o canto superior esquerdo do ecrã.
   - **Campos específicos do tipo** — aparecem após seleccionar o tipo (ex.:
     tamanho de letra, largura/altura, direcção).
4. Clique em **Create**. O elemento é enviado para `POST /api/elements`, aparece
   imediatamente na lista de elementos e fica visível no canvas de
   pré-visualização.

O elemento é também guardado automaticamente em LittleFS quando criado através
da caixa de diálogo (o firmware chama `config.save()` em `POST /api/elements`).

---

## 6. Editar um elemento

**Através do painel de propriedades:**

1. Clique numa linha da lista de elementos para a seleccionar.
2. O painel de propriedades abre à direita (ou numa modal em ecrãs estreitos).

   ![Element editor panel](../img/webui/03-element-editor.png)

3. Altere o valor de qualquer propriedade. Cada alteração é enviada para
   `PUT /api/elements/<name>` imediatamente e reflectida no canvas de
   pré-visualização sem recarregar a página.

**Através de arrastar e largar no canvas:**

1. Clique num elemento no canvas de pré-visualização para o seleccionar.
2. Arraste-o para uma nova posição. Os valores x/y no painel de propriedades
   actualizam-se enquanto arrasta, e o OLED do hardware actualiza em tempo real.
3. Solte para confirmar a nova posição. O firmware persiste a alteração em
   LittleFS automaticamente.

---

## 7. Resumo dos tipos de elementos

| Tipo | Finalidade |
|---|---|
| `text` | Apresenta uma cadeia de texto utilizando um de cinco tipos de letra bitmap integrados |
| `bar` | Barra de progresso/nível horizontal ou vertical |
| `rect` | Rectângulo preenchido ou com contorno, opcionalmente com cantos arredondados |
| `line` | Linha horizontal ou vertical de comprimento fixo |
| `wifi_icon` | Glifo de sinal WiFi com escala automática baseado no RSSI em tempo real |

Consulte a [Referência de Elementos](elements.md) para a listagem completa de
propriedades de cada tipo.

---

## 8. Elementos de sistema

Os elementos de sistema são criados automaticamente no primeiro arranque e
recriados se estiverem em falta. Os seus nomes são reservados; não os reutilize
para elementos de utilizador.

| Nome | Tipo | Posição predefinida | Descrição |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Endereço IP actual do dispositivo |
| `sys_rssi` | `text` | x=0, y=12 | Intensidade do sinal WiFi, ex.: `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Tempo decorrido desde o último arranque, ex.: `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Data e hora actuais via NTP, formatadas com strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Ícone de intensidade de sinal WiFi (glifo de 4 barras) |

O elemento `sys_datetime` utiliza a propriedade `format` (predefinição:
`"%H:%M %d.%m."`) para controlar como a data e a hora são apresentadas. Pode
alterar o formato no painel de propriedades usando quaisquer directivas strftime,
por exemplo:

- `"%H:%M"` — apenas horas e minutos
- `"%d.%m.%Y"` — dia/mês/ano
- `"%a %H:%M"` — dia da semana abreviado + hora

---

## 9. Guardar a configuração

As edições feitas através do **painel de propriedades** e do **arrastar e
largar** são enviadas para o firmware imediatamente via REST e têm efeito no
OLED do hardware sem qualquer acção de gravação. Contudo, são também
automaticamente persistidas em LittleFS pelo firmware em cada chamada `PUT`.

As edições enviadas directamente via **WebSocket** (ex.: a partir de um script
externo) actualizam os valores dos elementos em memória e o ecrã em tempo real,
mas **não** são automaticamente guardadas na flash. Chame `POST /api/save` (ou
clique no botão **Save** na interface web) após uma série de actualizações de
valores via WebSocket se desejar que sobrevivam a um reinício.

O botão Save na interface web chama `POST /api/save` e apresenta uma confirmação
assim que o firmware responde.

---

## 10. Importar e exportar

### Exportar

Clique em **Export** para descarregar a lista de elementos actual como ficheiro
JSON. O ficheiro contém o estado serializado completo de todos os elementos
(incluindo os elementos de sistema). Exemplo:

```json
[
  {
    "name": "sys_ip",
    "type": "text",
    "x": 0,
    "y": 0,
    "visible": true,
    "isSystem": true,
    "fontSize": "small",
    "value": "192.168.1.42",
    "align": "left"
  },
  {
    "name": "temp",
    "type": "text",
    "x": 0,
    "y": 50,
    "visible": true,
    "isSystem": false,
    "fontSize": "medium",
    "value": "21.5 °C",
    "align": "left"
  }
]
```

### Importar

Clique em **Import** e seleccione um ficheiro JSON exportado anteriormente. A
operação de importação chama `POST /api/import`, que:

1. Remove todos os elementos actuais da memória.
2. Carrega os elementos do JSON enviado.
3. Chama `ensureSystemElements()` para readicionar os elementos de sistema em falta.
4. Guarda o resultado em LittleFS.

**Atenção:** A importação substitui todos os elementos actuais. Exporte primeiro
se quiser uma cópia de segurança. Os elementos de sistema são sempre recriados
mesmo que estejam ausentes do ficheiro de importação, pelo que o ecrã permanece
funcional.

---

## 11. Actualizações em tempo real via WebSocket

A interface web mantém uma ligação WebSocket persistente a `ws://<ip>/ws`. Este
mesmo endpoint está disponível para aplicações externas para envio de valores com
alta frequência sem o overhead do HTTP.

O navegador utiliza o WebSocket para:

- Receber actualizações em tempo real do ecrã (dados de píxeis enviados pelo
  dispositivo).
- Apresentar um indicador de estado da ligação no cabeçalho (ponto verde =
  ligado, ponto vermelho = a reconnectar).
- Opcionalmente enviar actualizações de elementos a partir do painel de
  propriedades quando a latência é importante.

O código externo pode ligar-se ao mesmo WebSocket:

```javascript
const ws = new WebSocket("ws://192.168.1.42/ws");

ws.onopen = () => {
  // Update element "temp" to a new value
  ws.send(JSON.stringify({ name: "temp", value: "23.1 °C" }));
};

ws.onmessage = (event) => {
  const msg = JSON.parse(event.data);
  if (msg.ok) console.log("Update accepted");
  if (msg.error) console.error("Error:", msg.error);
};
```

O firmware responde a cada mensagem recebida com `{"ok":true}` em caso de
sucesso ou `{"error":"<reason>"}` em caso de falha. Consulte
[Referência da API — WebSocket](api.md#12-websocket) para o protocolo completo
de mensagens.
