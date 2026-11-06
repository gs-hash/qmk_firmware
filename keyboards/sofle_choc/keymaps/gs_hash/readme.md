# gs_hash — podświetlenie warstw

Kolory edytuj w `rgb_layers.h`. Tablica `layer_colors` używa tego samego
`LAYOUT(...)` i kolejności klawiszy co `keymaps` w `keymap.c`.

Dostępne nazwy: `LED_OFF`, `LED_GREEN`, `LED_BLUE`, `LED_CYAN`, `LED_RED`,
`LED_YELLOW`, `LED_MAGENTA`, `LED_WHITE`. Składowe RGB definiuje `led_palette`.

Każda warstwa jest niezależna. `LED_OFF` wygasza klawisz, bez dziedziczenia.
Pozycje przezroczyste i nieużywane są domyślnie wygaszone. Zmiana funkcji
klawisza w `keymap.c` nie zmienia automatycznie jego wpisu w mapie kolorów.
Przy kilku aktywnych warstwach wygrywa najwyższa: FN1 > SYM > NAV > BASE.

- BASE: zielony.
- NAV: zielone strzałki, niebieskie Home/PgUp/PgDn/End, czerwony Delete,
  turkusowe Ctrl+strzałki.
- SYM: żółte nawiasy, fioletowe operatory i symbole, turkusowe grawis/tylda,
  biały Caps Word.
- FN1: czerwone F1–F12, niebieskie multimedia, białe przełączanie RGB,
  żółta regulacja jasności.

Wszystkie kolory korzystają z aktualnej jasności RGB, z limitem ustawionym
w `config.h`. Włączanie/wyłączanie RGB, wygaszanie po bezczynności i uśpienie
pozostają obsługiwane przez RGB Matrix. Efekty są wyłączone; dawny przycisk
zmiany efektu na FN1 jest nieaktywny. Zapisany wcześniej tryb jest zastępowany
trybem statycznym przy uruchomieniu, bez zapisu trybu do EEPROM.

Kompilacja dla kontrolera Helios:

```sh
qmk compile -kb sofle_choc -km gs_hash -e CONVERT_TO=helios
```

Po zmianie map trzeba ponownie skompilować i wgrać firmware na obie połówki
(synchronizacja warstwy wymaga zgodnego firmware po obu stronach).
