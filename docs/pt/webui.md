# Guia da Interface Web

[← Voltar ao manual em português](README.md)

> A interface web em si está em alemão. Este guia apresenta o rótulo alemão de
> cada controlo juntamente com o seu significado, para que a interface possa ser
> utilizada independentemente do idioma de leitura.

## Índice

1. [Abrir a Interface Web](#1-abrir-a-interface-web)
2. [Disposição do ecrã](#2-disposição-do-ecrã)
3. [Canvas de pré-visualização em tempo real](#3-canvas-de-pré-visualização-em-tempo-real)
4. [Adicionar um elemento](#4-adicionar-um-elemento)
5. [Seleccionar e editar um elemento](#5-seleccionar-e-editar-um-elemento)
6. [Tipos de elementos](#6-tipos-de-elementos)
7. [Elementos de sistema](#7-elementos-de-sistema)
8. [Diálogo de definições](#8-diálogo-de-definições)
9. [Guardar, exportar e importar](#9-guardar-exportar-e-importar)
10. [Testador de API integrado](#10-testador-de-api-integrado)
11. [Modo de ecrã completo](#11-modo-de-ecrã-completo)

---

## 1. Abrir a Interface Web

Após o dispositivo se ligar à sua rede WiFi, o OLED apresenta o endereço IP
atribuído, por exemplo `192.168.1.42`. Abra um navegador em qualquer dispositivo
na mesma rede e aceda a:

```
http://192.168.1.42/
```

A página está incorporada no próprio firmware (PROGMEM), pelo que corresponde
sempre à versão do firmware instalado e não requer ligação à Internet.

![Visão geral da Interface Web](../img/webui/01-overview.png)

---

## 2. Disposição do ecrã

A página tem três áreas:

- **Cabeçalho** — o título `ESP32 Display Controller` com a versão do firmware
  e o nome da placa (ex.: `v1.0.0 / heltec-wifi-kit-32-v3`), seguido de cinco
  botões: **Vollbild** (ecrã completo), **Export** (exportar), **Import**
  (importar), **Einstellungen** (definições) e **Speichern** (guardar).
- **Painel canvas** (centro) — a pré-visualização em tempo real, os cinco botões
  de criação de elementos por baixo, e o testador de API integrado abaixo desses.
- **Painel de elemento** (direita, com o cabeçalho **Element**) — um menu
  pendente para escolher um elemento e o formulário de propriedades do elemento
  seleccionado.

---

## 3. Canvas de pré-visualização em tempo real

O canvas espelha o OLED a uma escala de 4× (um ecrã de 128×64 é apresentado como
512×256 px). O navegador efectua pedidos `GET /api/display` cerca de duas vezes
por segundo e redesenha o canvas, pelo que a pré-visualização acompanha o
hardware com um atraso de aproximadamente meio segundo. Os píxeis são
desenhados em ciano sobre preto — o mesmo conteúdo que o OLED físico apresenta.

Pode trabalhar directamente no canvas:

- **Clique** num elemento para o seleccionar — um contorno vermelho marca a selecção.
- **Arraste** um elemento seleccionado para o mover. Ao soltar, a nova posição é
  enviada para o dispositivo via `PUT /api/elements/<name>` e guardada na flash.
- **Clique num espaço vazio** para desseleccionar.

![Canvas de pré-visualização em tempo real](../img/webui/04-canvas-preview.png)

---

## 4. Adicionar um elemento

Cinco botões abaixo do canvas criam elementos, um por tipo:

| Botão | Cria |
|---|---|
| **+ Text** | um elemento de texto |
| **+ Balken** | um elemento de barra |
| **+ Rechteck** | um elemento de rectângulo |
| **+ Linie** | um elemento de linha |
| **+ WiFi Icon** | um elemento de ícone de sinal WiFi |

Clique num botão; o navegador solicita um nome (`Name des Elements:`). Introduza
um nome único e confirme. O elemento é criado via `POST /api/elements` com
propriedades predefinidas, guardado na flash, colocado na posição (10, 10) e
seleccionado imediatamente para que possa editá-lo.

Os nomes dos elementos têm de ser únicos — reutilizar um nome apresenta um erro.
O firmware suporta no máximo 20 elementos no total, incluindo os 5 elementos de
sistema.

---

## 5. Seleccionar e editar um elemento

Seleccione um elemento de uma de duas formas:

- escolha-o no menu pendente **Element** no topo do painel direito, ou
- clique nele no canvas.

O formulário de propriedades aparece então:

- **Name**, **Typ** (tipo) — só de leitura.
- **X**, **Y** — posição em píxeis do ecrã; (0, 0) é o canto superior esquerdo.
- **Sichtbar** (visível) — desmarque para ocultar o elemento sem o eliminar.
- **Campos específicos do tipo** — consulte a [secção 6](#6-tipos-de-elementos).
- **Loeschen** (eliminar) — remove o elemento após um pedido de confirmação.

Cada alteração é enviada imediatamente como `PUT /api/elements/<name>` e
persistida na flash; o canvas reflecte-a no próximo ciclo de consulta. Não
existe um passo de "aplicar" separado.

![Formulário de propriedades do elemento](../img/webui/02-element-editor.png)

---

## 6. Tipos de elementos

O formulário de propriedades apresenta campos diferentes consoante o tipo de
elemento:

| Tipo | Campos no formulário de propriedades (rótulo alemão — significado) |
|---|---|
| `text` | **Schriftgroesse** (tamanho de letra: tiny / small / medium / large / xlarge), **Ausrichtung** (alinhamento: Links / Mitte / Rechts), **Wert** (o valor de texto), **Datumsformat** (formato strftime — apresentado para `sys_datetime`) |
| `bar` | **Breite** (largura), **Hoehe** (altura), **Richtung** (direcção: horizontal / vertical), **Wert (0-1)** (nível de preenchimento) |
| `rect` | **Breite** (largura), **Hoehe** (altura), **Gefuellt** (preenchido), **Eckenradius** (raio dos cantos) |
| `line` | **Laenge** (comprimento), **Richtung** (direcção) |
| `wifi_icon` | **Breite** (largura), **Hoehe** (altura) |

Consulte a [Referência de Elementos](elements.md) para todas as propriedades, os
seus valores predefinidos e os valores permitidos.

---

## 7. Elementos de sistema

Os elementos de sistema são criados automaticamente no primeiro arranque e
recriados caso estejam em falta. Os seus nomes são reservados; não os reutilize
para elementos de utilizador.

| Nome | Tipo | Posição predefinida | Descrição |
|---|---|---|---|
| `sys_ip` | `text` | x=0, y=0 | Endereço IP actual do dispositivo |
| `sys_rssi` | `text` | x=0, y=12 | Intensidade do sinal WiFi, ex.: `-67 dBm` |
| `sys_uptime` | `text` | x=0, y=24 | Tempo decorrido desde o último arranque, ex.: `14m` |
| `sys_datetime` | `text` | x=0, y=36 | Data e hora actuais via NTP, formatadas com strftime |
| `sys_wifi` | `wifi_icon` | x=114, y=0 | Ícone de intensidade de sinal WiFi |

O elemento `sys_datetime` utiliza a propriedade `format` (predefinição:
`"%H:%M %d.%m."`) para controlar como a data e a hora são apresentadas. Pode
alterar o formato no formulário de propriedades (campo **Datumsformat**) usando
quaisquer directivas strftime, por exemplo:

- `"%H:%M"` — apenas horas e minutos
- `"%d.%m.%Y"` — dia/mês/ano
- `"%a %H:%M"` — dia da semana abreviado + hora

Os elementos de sistema aparecem no menu pendente **Element** com o sufixo
`(System)`. Podem ser reposicionados ou ocultados, mas se eliminados são
recriados nas suas posições predefinidas no próximo reinício.

---

## 8. Diálogo de definições

O botão **Einstellungen** abre um pequeno diálogo que apresenta:

- o **servidor NTP** utilizado para sincronização da hora (`pool.ntp.org`, fixo
  no firmware), e
- uma nota sobre a alteração das credenciais WiFi.

Feche-o com **Schliessen**. Para repor efectivamente as credenciais WiFi
guardadas, siga [Instalação → Repor as credenciais WiFi](installation.md#10-repor-as-credenciais-wifi).

---

## 9. Guardar, exportar e importar

- **Speichern** (guardar) — chama `POST /api/save`; o botão apresenta
  brevemente `Gespeichert!`. As edições feitas através do formulário de
  propriedades e do arrastar no canvas são *já* guardadas automaticamente — cada
  `PUT` persiste na flash. Um guardar explícito é principalmente útil após
  actualizações de valor enviadas do exterior (`POST /api/value/<name>` ou o
  endpoint WebSocket), que não guardam automaticamente.
- **Export** (exportar) — descarrega a lista completa de elementos como ficheiro
  JSON (`esp32_display_config.json`).
- **Import** (importar) — escolha um ficheiro JSON exportado anteriormente. Após
  confirmação, substitui todos os elementos via `POST /api/import`; os elementos
  de sistema em falta são recriados automaticamente.

---

## 10. Testador de API integrado

Por baixo do canvas a página lista os endpoints REST do dispositivo com controlos
interactivos para experimentar — pode enviar um pedido e ver a resposta sem
nenhuma ferramenta externa. A secção geral (**Allgemeine API Endpoints**) cobre
`GET /api/elements`, `POST /api/elements` e `POST /api/save`. Quando um elemento
está seleccionado, uma secção específica do elemento adiciona
`POST /api/value/<name>`, `PUT /api/elements/<name>` e
`DELETE /api/elements/<name>` para esse elemento.

Uma caixa **ioBroker Blockly Tipp** apresenta o HTTP POST exacto necessário para
enviar um valor a partir do ioBroker.

![Testador de API integrado](../img/webui/03-api-tester.png)

Para o protocolo completo consulte a [Referência da API](api.md); para
configurações prontas a usar com sistemas de automação residencial consulte o
[Guia de Integração](integration.md).

---

## 11. Modo de ecrã completo

O botão **Vollbild** oculta o cabeçalho, os botões de criação e o painel de
propriedades, e escala o canvas para preencher a janela — útil quando o próprio
navegador serve de ecrã. Um botão **Zurueck** (voltar) no canto permite sair do
modo de ecrã completo. Acrescentar `?fullscreen` ao URL
(`http://192.168.1.42/?fullscreen`) abre a página directamente em modo de ecrã
completo.
