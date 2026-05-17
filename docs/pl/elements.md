# Dokumentacja elementów

[← Powrót do podręcznika polskiego](README.md)

## Spis treści

1. [Właściwości wspólne](#1-w%C5%82a%C5%9Bciwo%C5%9Bci-wsp%C3%B3lne)
2. [Element text](#2-element-text)
3. [Element bar](#3-element-bar)
4. [Element rect](#4-element-rect)
5. [Element line](#5-element-line)
6. [Element wifi_icon](#6-element-wifi_icon)
7. [Elementy systemowe](#7-elementy-systemowe)

---

## 1. Właściwości wspólne

Poniższe właściwości są obecne w każdym elemencie niezależnie od jego typu:

| Właściwość | Typ | Domyślna | Opis |
|---|---|---|---|
| `name` | string | — (wymagana) | Unikalny identyfikator. Używany jako segment URL w wywołaniach REST. |
| `type` | string | — (wymagany) | Jeden z typów: `text`, `bar`, `rect`, `line`, `wifi_icon`. |
| `x` | integer | `0` | Lewy brzeg elementu w pikselach wyświetlacza. Punkt (0, 0) to lewy górny róg. |
| `y` | integer | `0` | Górny brzeg elementu w pikselach wyświetlacza. |
| `visible` | boolean | `true` | Gdy `false`, element zajmuje swoją pozycję, ale nie jest renderowany. |
| `isSystem` | boolean | `false` | Ustaw na `true` dla elementów zarządzanych przez system (`sys_*`). Elementy systemowe są automatycznie odtwarzane po uruchomieniu, jeśli brakuje. |

Nazwy elementów są rozróżniane ze względu na wielkość liter i muszą być unikalne na
całej liście elementów. Nazwy zaczynające się od `sys_` są zarezerwowane dla elementów
systemowych.

---

## 2. Element `text`

Renderuje ciąg UTF-8 na wyświetlaczu, używając jednej z pięciu wbudowanych
monochromatycznych czcionek bitmapowych z U8g2.

### Właściwości

| Właściwość | Typ | Domyślna | Opis |
|---|---|---|---|
| `fontSize` | string | `"small"` | Identyfikator rozmiaru czcionki. Zob. tabela poniżej. |
| `value` | string | `""` | Ciąg tekstowy do wyświetlenia. |
| `format` | string | (brak) | Szablon formatu strftime. Używany przez `sys_datetime` do renderowania bieżącej daty/godziny. Nie ma efektu na elementach tekstowych użytkownika (ustaw `value` bezpośrednio). |
| `align` | string | `"left"` | Wyrównanie tekstu: `"left"`, `"center"` lub `"right"`. Wyrównanie jest względne do pozycji x elementu. |

### Rozmiary czcionek

Każda wartość `fontSize` wybiera stałą czcionkę bitmapową U8g2 wbudowaną w firmware:

| `fontSize` | Czcionka U8g2 | Rozmiar komórki | Typowe zastosowanie |
|---|---|---|---|
| `"tiny"` | `u8g2_font_5x7_tr` | 5×7 px | Gęste linie statusu, etykiety |
| `"small"` | `u8g2_font_6x10_tr` | 6×10 px | Domyślna; mieści ~6 wierszy na wyświetlaczu 64 px |
| `"medium"` | `u8g2_font_7x14_tr` | 7×14 px | Czytelne wartości |
| `"large"` | `u8g2_font_10x20_tr` | 10×20 px | Wyróżnione odczyty |
| `"xlarge"` | `u8g2_font_logisoso32_tr` | ~32 px wysokości | Pojedyncza duża wartość (np. temperatura) |

Czcionki `tiny`–`large` mają stałą szerokość — nazwa koduje rozmiar komórki w pikselach;
`xlarge` używa dużej czcionki wyświetlaczowej `logisoso32`.

### Przykład JSON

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

### Przykład formatu sys_datetime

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

## 3. Element `bar`

Renderuje prostokątny pasek postępu wypełniający się od jednego końca ku drugiemu
na podstawie znormalizowanej wartości zmiennoprzecinkowej.

### Właściwości

| Właściwość | Typ | Domyślna | Opis |
|---|---|---|---|
| `width` | integer | `20` | Całkowita szerokość paska w pikselach. |
| `height` | integer | `8` | Całkowita wysokość paska w pikselach. |
| `direction` | string | `"horizontal"` | Kierunek wypełnienia: `"horizontal"` (od lewej do prawej) lub `"vertical"` (od dołu do góry). |
| `value` | float | `0.0` | Poziom wypełnienia, ograniczony do `[0.0, 1.0]`. `0.0` = pusty, `1.0` = całkowicie wypełniony. |

Obrys paska jest zawsze rysowany; wypełnienie jest proporcjonalne do `value`.

### Przykład JSON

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

## 4. Element `rect`

Renderuje wypełniony lub obrysowany prostokąt, opcjonalnie z zaokrąglonymi rogami.

### Właściwości

| Właściwość | Typ | Domyślna | Opis |
|---|---|---|---|
| `width` | integer | `20` | Szerokość prostokąta w pikselach. |
| `height` | integer | `10` | Wysokość prostokąta w pikselach. |
| `filled` | boolean | `false` | Gdy `true`, wnętrze prostokąta jest wypełnione białymi pikselami. Gdy `false`, rysowany jest tylko obrys. |
| `radius` | integer | `0` | Promień zaokrąglenia rogów w pikselach. `0` = prostokątne rogi. Wartości większe niż połowa krótszego wymiaru są ograniczane przez U8g2. |

### Przykład JSON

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

## 5. Element `line`

Renderuje poziomą lub pionową linię o stałej długości.

### Właściwości

| Właściwość | Typ | Domyślna | Opis |
|---|---|---|---|
| `length` | integer | `20` | Długość linii w pikselach. |
| `direction` | string | `"horizontal"` | Orientacja: `"horizontal"` (rozciąga się w prawo od x,y) lub `"vertical"` (rozciąga się w dół od x,y). |

Linia jest rysowana od punktu (x, y) w określonym kierunku. Ma zawsze szerokość
1 piksela (minimalna szerokość linii U8g2).

### Przykład JSON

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

## 6. Element `wifi_icon`

Renderuje symbol siły sygnału WiFi, którego liczba kresek jest automatycznie dobierana
na podstawie bieżącej wartości RSSI. Element jest używany głównie przez systemowy
element `sys_wifi`, ale może być też umieszczony ręcznie.

### Właściwości

| Właściwość | Typ | Domyślna | Opis |
|---|---|---|---|
| `width` | integer | `14` | Szerokość obszaru ograniczającego glifu w pikselach. |
| `height` | integer | `12` | Wysokość obszaru ograniczającego glifu w pikselach. |

### Progi RSSI

| RSSI | Glif |
|---|---|
| > −50 dBm | 4 kreski (silny sygnał) |
| > −65 dBm | 3 kreski (średni sygnał) |
| > −80 dBm | 2 kreski (słaby sygnał) |
| ≤ −80 dBm | 1 kreska (bardzo słaby / brak połączenia) |

Glif jest rysowany przez silnik wyświetlacza oprogramowania układowego na podstawie
bieżącego RSSI w chwili renderowania; sam element nie przechowuje wartości RSSI.

### Przykład JSON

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

## 7. Elementy systemowe

Elementy systemowe są tworzone automatycznie przy pierwszym uruchomieniu przez
`ConfigManager::createDefaults()` i ponownie zapewniane przy każdym kolejnym
uruchomieniu przez `ensureSystemElements()`. Ich domyślne pozycje i właściwości:

| Nazwa | Typ | x | y | Czcionka | Domyślna wartość | Uwagi |
|---|---|---|---|---|---|---|
| `sys_ip` | `text` | 0 | 0 | `small` | `"0.0.0.0"` | Aktualizowana do adresu IP urządzenia po połączeniu z WiFi |
| `sys_rssi` | `text` | 0 | 12 | `small` | `"0 dBm"` | Aktualizowana z bieżącym odczytem RSSI |
| `sys_uptime` | `text` | 0 | 24 | `small` | `"0m"` | Czas upływający od ostatniego restartu |
| `sys_datetime` | `text` | 0 | 36 | `small` | `"NTP..."` | Data/godzina przez NTP; format `"%H:%M %d.%m."` |
| `sys_wifi` | `wifi_icon` | 114 | 0 | — | — | Górny prawy róg; 14×12 px; automatyczny glif RSSI |

Pełny opis działania znajdziesz w [Interfejs Web UI — Elementy systemowe](webui.md#7-elementy-systemowe).

Możesz zmienić pozycję lub ukryć dowolny element systemowy przez `PUT /api/elements/<name>`
bez wpływu na automatyczne aktualizacje jego wartości. Na przykład, aby przenieść
`sys_ip` na dół ekranu:

```bash
curl -X PUT http://192.168.1.42/api/elements/sys_ip \
  -H "Content-Type: application/json" \
  -d '{"y": 56}'
```
