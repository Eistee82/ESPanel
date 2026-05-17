# FAQ / Resolução de Problemas

[← Voltar ao manual em português](README.md)

---

## A interface web não carrega / a página está em branco

A interface web está incorporada directamente no firmware (PROGMEM), pelo que
uma gravação de firmware bem-sucedida inclui sempre a interface — `http://<ip>/`
nunca devolve um erro `404`.

Se a página não carregar de todo:

1. Confirme que o dispositivo está na sua rede — o IP está apresentado no OLED.
   Faça um ping.
2. Certifique-se de que está a utilizar `http://` e não `https://` — o firmware
   serve apenas HTTP simples.
3. Alguns navegadores guardam em cache uma página antiga. Recarregue com
   bypass de cache (Ctrl+F5).

Se a página carregar mas o canvas de pré-visualização permanecer preto, o
subsistema de ecrã do firmware pode não ter sido inicializado — desligue e
volte a ligar o dispositivo.

---

## O ecrã permanece em branco após a gravação

Possíveis causas:

1. **Ambiente PlatformIO incorrecto** — verifique se o env compilado corresponde
   ao seu hardware. Cada env define o driver do ecrã e os números de pinos
   através de flags de compilação. Consulte a
   [tabela de placas suportadas](installation.md#2-placas-suportadas).

2. **Incompatibilidade de pinos numa placa genérica** — se estiver a utilizar um
   ESP32 básico com um OLED externo, verifique se a ligação SDA e SCL corresponde
   aos valores `PIN_SDA` / `PIN_SCL` em `platformio.ini` para o env escolhido.

3. **Placas Heltec (V2 / V3)** — o OLED Heltec requer um pulso de reset de
   hardware e a activação da alimentação Vext antes de responder. Ambos são
   tratados automaticamente pelo firmware para todos os ambientes `heltec-*` —
   não é necessária nenhuma acção do utilizador. Se estiver a utilizar um env
   personalizado para uma placa Heltec, certifique-se de que
   `BOARD_HELTEC_WIFI_KIT_32_V2` ou `BOARD_HELTEC_WIFI_KIT_32_V3` está definido
   nas suas flags de compilação para que o firmware aplique a sequência de
   arranque correcta.

---

## O WiFi nunca liga / o portal cativo não aparece

1. Ligue-se ao ponto de acesso WiFi aberto `ESP32-Display` a partir de um
   telemóvel ou portátil.
2. Se o portal cativo não aparecer automaticamente, abra um navegador e aceda a
   `http://192.168.4.1`.
3. Seleccione **Configure WiFi**, escolha a sua rede, introduza a palavra-passe
   e guarde.

Se o portal já foi dispensado com credenciais incorrectas, o dispositivo
continuará a tentar ligar-se e não reabrirá o portal por si mesmo. Para repor
as credenciais armazenadas, apague a flash e regrave:

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Uma reposição por botão (manter BOOT/FLASH pressionado durante 3 s no arranque)
está planeada para uma versão futura do firmware.

---

## Um elemento que criei desaparece após o reinício do dispositivo

As alterações enviadas via **WebSocket** ou **`POST /api/value/<name>`**
actualizam o ecrã em tempo real, mas não são automaticamente guardadas na flash.
Chame `POST /api/save` (ou clique no botão **Save** na interface web) para
persistir o estado actual:

```bash
curl -X POST http://192.168.1.42/api/save
```

As alterações feitas através de `POST /api/elements`, `PUT /api/elements/<name>`
e `DELETE /api/elements/<name>` são guardadas automaticamente em LittleFS —
não é necessária nenhuma chamada explícita de gravação para essas operações.

---

## Quantos elementos posso adicionar?

O firmware impõe um limite de **20 elementos** (`MAX_ELEMENTS` definido em
`include/config_manager.h`). Isto inclui os elementos de sistema (dos quais
existem 5 por predefinição). Portanto, é possível adicionar até **15 elementos
definidos pelo utilizador** juntamente com os elementos de sistema predefinidos.

Se `POST /api/elements` devolver **507 Insufficient Storage**, o limite foi
atingido. Elimine um elemento existente antes de adicionar um novo.

---

## Posso usar um ecrã de 128×32, 64×48 ou ligado por SPI?

Sim. Seleccione o ambiente PlatformIO adequado para o seu ecrã:

| Ecrã | Env |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48 (Wemos OLED Shield) | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` |

Consulte a [tabela completa de placas suportadas](installation.md#2-placas-suportadas)
para todos os 14 ambientes e as suas atribuições de pinos.

---

## Posso usar um ecrã TFT a cores ou E-Paper?

De momento, não. O firmware utiliza o framebuffer monocromático de 1 bpp do
U8g2; os ecrãs a cores requerem um formato de píxel e um modelo de espaço de
cor fundamentalmente diferentes. O suporte a E-Paper também não está
actualmente implementado, devido aos diferentes requisitos de ciclo de
actualização.

O suporte a tecnologias de ecrã adicionais está registado como trabalho futuro.
Os PRs são bem-vindos — consulte [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## Qual é o idioma principal / autoritativo da documentação?

**Inglês** (`docs/en/`) é o idioma principal. Todas as outras versões de idioma
em `docs/<lang>/` são traduzidas a partir do inglês e mantidas sincronizadas
tanto quanto possível. Se encontrar uma discrepância entre uma tradução e a
versão inglesa, a versão inglesa é a correcta.

São bem-vindas contribuições para traduzir ou actualizar a documentação noutros
idiomas, sob a forma de pull requests.

---

## Como encontro o endereço IP do dispositivo após o primeiro arranque?

Após a conclusão da configuração no portal cativo, o dispositivo reinicia,
liga-se à sua rede WiFi e apresenta o endereço IP atribuído no OLED (renderizado
pelo elemento de sistema `sys_ip` no canto superior esquerdo do ecrã, ex.:
`192.168.1.42`).

Abra `http://<esse-ip>/` num navegador na mesma rede para aceder à interface web.

Se o OLED estiver danificado ou não estiver a renderizar, pode encontrar o
endereço IP do dispositivo na tabela de clientes DHCP do seu router — procure
um dispositivo com o nome `ESP32-Display` ou com o prefixo MAC da Espressif
Systems.

---

## A ligação WebSocket continua a cair

O handler WebSocket do firmware chama `ws.cleanupClients()` em cada iteração do
ciclo principal para libertar ligações obsoletas. Se estiver a enviar
actualizações muito rapidamente a partir de um script externo (ex.: mais
rapidamente que ~10 Hz), experimente:

- Agrupar múltiplas actualizações de propriedades numa única mensagem JSON em
  vez de enviar mensagens separadas para cada propriedade.
- Adicionar um pequeno atraso entre mensagens (pelo menos 50–100 ms por mensagem
  de um único cliente).
- Utilizar a API REST (`POST /api/value/<name>`) em vez do WebSocket para
  actualizações pouco frequentes — adiciona ligeiramente mais overhead por
  chamada, mas é mais tolerante a tráfego em rajadas.

---

## Onde posso reportar um erro ou solicitar uma funcionalidade?

Abra uma issue no repositório GitHub:
`https://github.com/Eistee82/ESP.IoT.Display/issues`

Para problemas de segurança, leia [SECURITY.md](../../SECURITY.md) antes de
publicar publicamente.
