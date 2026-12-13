# Test odbioru bez aktywnego podciągania GP1

Wersja diagnostyczna gs_hash dla Heliosa: 57600 baud, z wejściem o wysokiej
impedancji podczas odbioru zamiast aktywnego podtrzymywania stanu wysokiego
przez wyjście 2 mA. Wymaga warunkowej zmiany w sterowniku serial_vendor.c.
Makro HELIOS_DIAG_PASSIVE_RX włącza tę zmianę tylko w tym wariancie.

Powód: oba GP1 przeszły testy statyczne, ale po połączeniu kontrolerów oscyloskop
pokazuje około 2,2 V zamiast niskiego poziomu podczas części transmisji.
Ten test wyłącza mechanizm, w którym odbiornik aktywnie wystawia stan wysoki,
a nadajnik ma go przezwyciężyć. Nie jest to dowód uszkodzenia konkretnego GPIO.

```sh
PATH="$HOME/.local/share/qmk/bin:$PATH" qmk compile -kb sofle_choc -km gs_hash_passive_rx -e CONVERT_TO=helios
```

## Wykonanie

1. Odłącz USB od obu połówek, rozłącz TRRS.
2. Wgraj sofle_choc_gs_hash_passive_rx_helios.uf2 na obie połówki, każdą osobno.
3. Odłącz wszystkie USB. Połącz TRRS.
4. Na jednej połowie połącz GP1 — rezystor 10 kΩ — 3,3 V. Wystarczy jeden
   rezystor na wspólną linię. Nie używaj RAW/5 V ani bezpośredniego zwarcia.
5. Podłącz USB tylko do lewej. Sprawdź klawisze prawej i przebieg GP1 względem
   GND (sonda x10, DC, 1 V/div, 100 us/div, trigger falling około 1,5 V).
6. Zapisz: działanie klawiszy, poziom niski dalszych impulsów, czas narastania.

Na obu zdjęciach Heliosów widoczny jest spód z USB u góry. Licząc wyłącznie
przylutowane styki boczne: GP1 = drugi po prawej; GND = drugi po lewej;
3,3 V = czwarty po lewej. Pierwszy po lewej to RAW/5 V, NIE punkt do rezystora.
Rezystor i sondy mocuj stabilnie; przepinaj przy odłączonym USB.

Jeżeli 2,2 V zniknie i klawiatura zadziała, test wskazuje problem związany z
aktywnym podciąganiem w tej konfiguracji, ale nie rozstrzyga przyczyny ani
sprawności całego kontrolera. Jeśli napięcia się poprawią, a komunikacja nie,
sprawdź również czas narastania: 10 kΩ może być zbyt słabe przy dużej pojemności
kabla. Nie traktuj tej wersji jako zweryfikowanej trwałej naprawy.

Przywrócenie: odłącz USB, usuń rezystor, rozłącz TRRS i wgraj na obie połowy
sofle_choc_gs_hash_helios.uf2. Dopiero bez zasilania ponownie połącz TRRS.
