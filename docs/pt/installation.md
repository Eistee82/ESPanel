# Instalação

[← Voltar ao manual em português](README.md)

## Índice

1. [Visão geral do hardware](#1-visão-geral-do-hardware)
2. [Placas suportadas](#2-placas-suportadas)
3. [Pré-requisitos de software](#3-pré-requisitos-de-software)
4. [Clonar o repositório](#4-clonar-o-repositório)
5. [Compilar o firmware](#5-compilar-o-firmware)
6. [Gravar o firmware](#6-gravar-o-firmware)
7. [Gravar o sistema de ficheiros](#7-gravar-o-sistema-de-ficheiros-opcional)
8. [Primeiro arranque — portal cativo WiFi](#8-primeiro-arranque--portal-cativo-wifi)
9. [Aceder à Interface Web](#9-aceder-à-interface-web)
10. [Repor as credenciais WiFi](#10-repor-as-credenciais-wifi)

---

## 1. Visão geral do hardware

O ESP.IoT.Display funciona numa grande variedade de placas de desenvolvimento da
família ESP32 equipadas com um OLED ou LCD monocromático. Todas as atribuições de
pinos específicas de cada placa (SDA, SCL, RST, Vext) são definidas através de
flags de compilação no `platformio.ini` — o código-fonte do firmware é
independente da placa.

As duas plataformas de referência testadas em hardware são:

- **TTGO LoRa32 v1** (ESP32, SSD1306 128×64 integrado) — placa de referência
  principal para desenvolvimento e produção.
- **Heltec WiFi Kit 32 V3** (ESP32-S3, SSD1306 128×64 integrado) — segunda
  plataforma testada; o reset de hardware (RST) e a gestão de energia Vext do
  OLED são tratados automaticamente pelo firmware.

Diagramas de pinagem do hardware:

![TTGO LoRa32 pinout](../img/hardware/ttgo-lora32-pinout.svg)
![Heltec WiFi Kit 32 V3 pinout](../img/hardware/heltec-wifi-kit-32-v3-pinout.svg)

---

## 2. Placas suportadas

Todos os 14 ambientes PlatformIO definidos em `platformio.ini`:

| Placa | Ecrã | PlatformIO env | Notas |
|---|---|---|---|
| TTGO LoRa32 v1 | SSD1306 128×64 (I2C) | `ttgo-lora32` | Ambiente padrão; placa de teste principal |
| ESP32 dev board | SSD1306 128×64 (I2C) | `esp32-ssd1306-i2c` | esp32dev genérico, SDA=21 SCL=22 |
| ESP32 dev board | SH1106 128×64 (I2C) | `esp32-sh1106-i2c` | Comum em módulos OLED 1.3" económicos |
| ESP32 dev board | SSD1306 128×32 (I2C) | `esp32-ssd1306-128x32` | Ecrã compacto 0.91" |
| ESP32-S3 dev board | SSD1306 128×64 (I2C) | `esp32-s3-ssd1306` | USB CDC activado; SDA=8 SCL=9 |
| ESP32-C3 dev board | SSD1306 128×64 (I2C) | `esp32-c3-ssd1306` | Núcleo RISC-V; USB CDC activado; SDA=5 SCL=6 |
| Heltec WiFi Kit 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v2` | Revisão ESP32 mais antiga; SDA=4 SCL=15 |
| Heltec WiFi Kit 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-kit-32-v3` | ESP32-S3; Vext+RST geridos pelo firmware |
| Heltec WiFi LoRa 32 V2 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v2` | Rádio LoRa presente; apenas OLED utilizado |
| Heltec WiFi LoRa 32 V3 | SSD1306 128×64 (I2C) | `heltec-wifi-lora-32-v3` | ESP32-S3 + SX1262; apenas OLED utilizado |
| Wemos LOLIN32 OLED | SSD1306 128×64 (I2C) | `wemos-lolin32-oled` | OLED integrado; SDA=5 SCL=4 |
| Wemos D1 Mini + módulo | SSD1306 128×64 (I2C) | `wemos-d1-mini-ssd1306` | ESP8266; SDA=4 SCL=5 |
| Wemos D1 Mini + shield | SSD1306 64×48 (I2C) | `wemos-d1-mini-oled-shield` | ESP8266 + Wemos OLED shield |
| ESP32 dev board | Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` | Ecrã SPI; SCK=18 MOSI=23 CS=5 DC=16 RST=17 |

> São bem-vindas mais placas — consulte [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## 3. Pré-requisitos de software

| Ferramenta | Versão | Necessária para |
|---|---|---|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation.html) | 6.x | Compilação e gravação |
| VSCode + extensão PlatformIO | qualquer | Alternativa GUI opcional ao PIO Core |
| Python | 3.11+ | Scripts de teste e scripts auxiliares em `scripts/` |
| MinGW / GCC (Windows) | qualquer | Opcional — testes unitários nativos (`pio test -e native`) |

O PlatformIO Core pode ser instalado de forma independente (sem IDE):

```bash
pip install platformio
```

Ou instale a extensão **PlatformIO IDE** no VSCode e utilize o terminal
integrado para todos os comandos `pio`.

---

## 4. Clonar o repositório

```bash
git clone https://github.com/Eistee82/ESP.IoT.Display.git
cd ESP.IoT.Display
```

Todos os comandos seguintes assumem a raiz do projecto como directório de trabalho.

---

## 5. Compilar o firmware

Compilar um ambiente específico:

```bash
pio run -e ttgo-lora32
```

Substitua `ttgo-lora32` por qualquer ambiente da tabela acima. O resultado da
compilação (`.pio/build/<env>/firmware.bin`) é criado automaticamente.

Para compilar todos os ambientes de uma só vez:

```bash
pio run
```

O ambiente predefinido (`ttgo-lora32`) é compilado quando se executa `pio run`
sem o argumento `-e`.

---

## 6. Gravar o firmware

```bash
pio run -e <env> -t upload
```

**Windows** — se o PlatformIO não detectar a porta COM automaticamente,
especifique-a explicitamente:

```bash
pio run -e ttgo-lora32 -t upload --upload-port COM3
```

**Linux / macOS** — utilize o caminho do dispositivo:

```bash
pio run -e ttgo-lora32 -t upload --upload-port /dev/ttyUSB0
```

**Placas ESP32-S3** (ex.: `heltec-wifi-kit-32-v3`, `esp32-s3-ssd1306`) podem
precisar de entrar manualmente no modo de download se o circuito de reset
automático não estiver presente: mantenha pressionado o botão **BOOT**, prima
**RST** e depois solte **BOOT**. A gravação inicia automaticamente assim que o
chip estiver no modo de download.

---

## 7. Gravar o sistema de ficheiros (opcional)

A interface web **não** é um ficheiro separado no dispositivo — é comprimida e
incorporada directamente no firmware (PROGMEM) pelo script
`scripts/gen_html_content.py` durante a compilação. Uma gravação normal do
firmware (`-t upload`) já inclui a interface web completa, pelo que abrir
`http://<ip>/` nunca devolve um erro `404`.

A partição LittleFS é utilizada apenas para guardar a configuração dos elementos
(`/config.json`). Nas placas ESP32 / ESP32-S3 / ESP32-C3 o firmware formata esta
partição automaticamente no primeiro arranque (`LittleFS.begin(true)`) — não é
necessária nenhuma acção.

Nas placas **ESP8266** o LittleFS não é formatado automaticamente. Gravar uma
imagem do sistema de ficheiros uma vez garante que a configuração pode ser
guardada desde o primeiro arranque:

```bash
pio run -e <env> -t uploadfs
```

Esta é a única situação em que `uploadfs` é necessário. O conteúdo do directório
`data/` é apenas utilizado durante a compilação e não é lido pelo firmware em
tempo de execução.

---

## 8. Primeiro arranque — portal cativo WiFi

No primeiro arranque (ou após uma reposição das credenciais), o dispositivo não
consegue ligar-se a nenhuma rede WiFi porque nenhuma foi configurada ainda.
Entra em modo de ponto de acesso e executa um portal cativo:

1. O dispositivo abre um **ponto de acesso WiFi aberto** com o nome **`ESP32-Display`**.
2. Ligue-se a ele a partir do seu telemóvel, portátil ou tablet — sem palavra-passe.
3. Uma página de portal cativo abre automaticamente. Se não aparecer ao fim de
   alguns segundos, abra um navegador e aceda a `http://192.168.4.1`.
4. Toque em **Configure WiFi**.
5. Seleccione a sua rede doméstica ou de escritório na lista de redes
   detectadas, introduza a palavra-passe e toque em **Save**.
6. O dispositivo reinicia e liga-se à sua rede WiFi.
7. O OLED apresenta o endereço IP atribuído (ex.: `192.168.1.42`).

![OLED a apresentar o IP do dispositivo após o primeiro arranque](../img/display/heltec-default.png)

---

## 9. Aceder à Interface Web

Assim que o dispositivo tiver um endereço IP (visível no OLED), abra um
navegador web em qualquer dispositivo na mesma rede e aceda a:

```
http://<ip-do-oled>/
```

Guarde este URL nos favoritos — o IP é normalmente estável se o seu router
atribuir endereços por MAC.

---

## 10. Repor as credenciais WiFi

Se precisar de mover o dispositivo para uma rede diferente ou se as credenciais
armazenadas estiverem incorrectas, o método de reposição mais simples é
**apagar a partição LittleFS** e regravar tanto o firmware como o sistema de
ficheiros:

```bash
# Apagar completamente a flash (substitui todas as partições)
pio run -e <env> -t erase

# Depois gravar firmware + sistema de ficheiros de novo
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Após o apagamento, o dispositivo executa novamente a configuração do portal
cativo no primeiro arranque.

Uma reposição por botão (manter FLASH/BOOT pressionado durante 3 s no arranque)
está planeada para uma versão futura. Por enquanto, o método de apagamento e
regravação é a abordagem suportada.
