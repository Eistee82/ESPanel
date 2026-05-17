# FAQ / Rozwiązywanie problemów

[← Powrót do podręcznika polskiego](README.md)

---

## Interfejs Web UI nie ładuje się / strona jest pusta

Interfejs Web UI jest wbudowany bezpośrednio w oprogramowanie układowe (PROGMEM),
więc pomyślne wgranie firmware zawsze go zawiera — `http://<ip>/` nigdy nie zwraca
błędu `404`.

Jeśli strona w ogóle się nie ładuje:

1. Sprawdź, czy urządzenie jest w sieci — jego adres IP jest widoczny na wyświetlaczu OLED. Spróbuj wykonać ping.
2. Upewnij się, że używasz `http://`, a nie `https://` — firmware działa wyłącznie na zwykłym HTTP.
3. Niektóre przeglądarki buforują starą stronę. Przeładuj z pominięciem pamięci podręcznej (Ctrl+F5).

Jeśli strona się ładuje, ale kanwa podglądu na żywo pozostaje czarna, podsystem wyświetlacza
firmware może nie być jeszcze zainicjalizowany — odłącz i podłącz zasilanie urządzenia.

---

## Wyświetlacz pozostaje pusty po wgraniu oprogramowania

Możliwe przyczyny:

1. **Błędne środowisko PlatformIO** — sprawdź, czy skompilowane środowisko odpowiada
   Twojemu sprzętowi. Każde środowisko ustawia sterownik wyświetlacza i numery pinów
   przez flagi kompilacji. Zob. [tabela obsługiwanych płytek](installation.md#2-obs%C5%82ugiwane-p%C5%82ytki).

2. **Niezgodność pinów na ogólnej płytce** — jeśli używasz zwykłego ESP32 z zewnętrznym
   wyświetlaczem OLED, sprawdź, czy okablowanie SDA i SCL odpowiada wartościom `PIN_SDA` /
   `PIN_SCL` w `platformio.ini` dla wybranego środowiska.

3. **Płytki Heltec (V2 / V3)** — wyświetlacz OLED Heltec wymaga impulsu sprzętowego
   resetowania i włączenia zasilania Vext przed odpowiedzią. Oba są obsługiwane
   automatycznie przez oprogramowanie układowe dla wszystkich środowisk `heltec-*` —
   żadna akcja użytkownika nie jest potrzebna. Jeśli używasz niestandardowego środowiska
   dla płytki Heltec, upewnij się, że `BOARD_HELTEC_WIFI_KIT_32_V2` lub
   `BOARD_HELTEC_WIFI_KIT_32_V3` jest zdefiniowane w flagach kompilacji, aby oprogramowanie
   układowe zastosowało prawidłową sekwencję startową.

---

## WiFi nigdy się nie łączy / captive portal nie pojawia się

1. Połącz się z otwartym punktem dostępowym WiFi `ESP32-Display` z telefonu lub laptopa.
2. Jeśli captive portal nie pojawi się automatycznie, otwórz przeglądarkę i przejdź
   pod adres `http://192.168.4.1`.
3. Wybierz **Configure WiFi**, wybierz swoją sieć, wprowadź hasło i zapisz.

Jeśli portal został już zamknięty z niepoprawnymi danymi logowania, urządzenie będzie
nadal próbowało się połączyć i nie otworzy portalu ponownie automatycznie. Aby
zresetować zapisane dane logowania, skasuj pamięć flash i wgraj ponownie:

```bash
pio run -e <env> -t erase
pio run -e <env> -t upload
pio run -e <env> -t uploadfs
```

Reset wyzwalany przyciskiem (przytrzymaj BOOT/FLASH przez 3 s przy włączaniu zasilania)
jest planowany w przyszłej wersji oprogramowania układowego.

---

## Utworzony element znika po restarcie urządzenia

Zmiany przesyłane przez **WebSocket** lub **`POST /api/value/<name>`** aktualizują
wyświetlacz w czasie rzeczywistym, ale nie są automatycznie zapisywane do pamięci flash.
Wywołaj `POST /api/save` (lub kliknij przycisk **Save** w interfejsie Web UI), aby
utrwalić bieżący stan:

```bash
curl -X POST http://192.168.1.42/api/save
```

Zmiany dokonane przez `POST /api/elements`, `PUT /api/elements/<name>` i
`DELETE /api/elements/<name>` są zapisywane do LittleFS automatycznie — dla tych
operacji nie jest potrzebne jawne wywołanie zapisywania.

---

## Ile elementów mogę dodać?

Oprogramowanie układowe narzuca limit **20 elementów** (`MAX_ELEMENTS` zdefiniowane w
`include/config_manager.h`). Wlicza się w to elementy systemowe (domyślnie jest ich 5).
Można zatem dodać do **15 elementów zdefiniowanych przez użytkownika** obok domyślnych
elementów systemowych.

Jeśli `POST /api/elements` zwraca **507 Insufficient Storage**, limit został osiągnięty.
Przed dodaniem nowego elementu usuń istniejący.

---

## Czy mogę używać wyświetlacza 128×32, 64×48 lub podłączonego przez SPI?

Tak. Wybierz odpowiednie środowisko PlatformIO dla swojego wyświetlacza:

| Wyświetlacz | Środowisko |
|---|---|
| SSD1306 128×32 | `esp32-ssd1306-128x32` |
| SSD1306 64×48 (Wemos OLED Shield) | `wemos-d1-mini-oled-shield` |
| Nokia 5110 / PCD8544 84×48 (SPI) | `esp32-nokia5110-spi` |

Pełną [tabelę obsługiwanych płytek](installation.md#2-obs%C5%82ugiwane-p%C5%82ytki) ze
wszystkimi 14 środowiskami i przypisaniami pinów znajdziesz w dokumentacji instalacji.

---

## Czy mogę używać kolorowego wyświetlacza TFT lub E-Paper?

Nie w tej chwili. Oprogramowanie układowe korzysta z monochromatycznego bufora ramki
1-bpp biblioteki U8g2; kolorowe wyświetlacze wymagają zasadniczo innego formatu pikseli
i modelu przestrzeni kolorów. Obsługa wyświetlaczy E-Paper również nie jest aktualnie
zaimplementowana ze względu na inne wymagania dotyczące cyklu odświeżania.

Wsparcie dla dodatkowych technologii wyświetlaczy jest planowane jako przyszła praca.
Zgłoszenia pull request są mile widziane — zob. [CONTRIBUTING.md](../../CONTRIBUTING.md).

---

## Który język jest wersją nadrzędną / autorytatywną dokumentacji?

**Angielski** (`docs/en/`) jest wersją nadrzędną. Wszystkie pozostałe wersje językowe
w `docs/<lang>/` są tłumaczeniami z angielskiego i aktualizowane w miarę możliwości.
W przypadku rozbieżności między tłumaczeniem a wersją angielską, wersja angielska
jest prawidłowa.

Wkład w tłumaczenie lub aktualizację dokumentacji w innych językach jest mile widziany
jako zgłoszenie pull request.

---

## Jak znaleźć adres IP urządzenia po pierwszym uruchomieniu?

Po zakończeniu konfiguracji przez captive portal urządzenie uruchamia się ponownie,
łączy z siecią WiFi i wyświetla przypisany adres IP na wyświetlaczu OLED (renderowany
przez element systemowy `sys_ip` w lewym górnym rogu ekranu, np. `192.168.1.42`).

Otwórz `http://<ten-ip>/` w przeglądarce w tej samej sieci, aby uzyskać dostęp do
interfejsu Web UI.

Jeśli wyświetlacz OLED jest uszkodzony lub nie renderuje, adres IP urządzenia możesz
znaleźć w tabeli klientów DHCP routera — szukaj urządzenia o nazwie `ESP32-Display`
lub z prefiksem MAC Espressif Systems.

---

## Połączenie WebSocket ciągle się zrywa

Procedura obsługi WebSocket oprogramowania układowego wywołuje `ws.cleanupClients()`
przy każdej iteracji pętli, aby zwalniać nieaktywne połączenia. Jeśli przesyłasz
aktualizacje bardzo szybko z zewnętrznego skryptu (np. szybciej niż ~10 Hz), spróbuj:

- Grupować wiele aktualizacji właściwości w jednej wiadomości JSON zamiast wysyłać
  osobne wiadomości dla każdej właściwości.
- Dodać krótkie opóźnienie między wiadomościami (co najmniej 50–100 ms na wiadomość
  z jednego klienta).
- Użyć interfejsu REST API (`POST /api/value/<name>`) zamiast WebSocket dla rzadkich
  aktualizacji — dodaje nieco większy narzut na wywołanie, ale jest bardziej odporny
  na nieregularny ruch.

---

## Gdzie mogę zgłosić błąd lub poprosić o funkcję?

Otwórz zgłoszenie w repozytorium GitHub:
`https://github.com/Eistee82/ESP.IoT.Display/issues`

W przypadku problemów z bezpieczeństwem przeczytaj [SECURITY.md](../../SECURITY.md)
przed publicznym zgłoszeniem.
