# Test wolniejszej komunikacji TRRS

Normalna keymapa gs_hash, z jedną zmianą: SELECT_SOFT_SERIAL_SPEED = 3.
Sterownik vendor na RP2040 używa wtedy 57600 zamiast domyślnych 230400 baud.
Piny, układ klawiszy, wykrywanie USB i podświetlenie pozostają jak w gs_hash.

```sh
PATH="$HOME/.local/share/qmk/bin:$PATH" qmk compile -kb sofle_choc -km gs_hash_serial_slow -e CONVERT_TO=helios
```

Wgraj `sofle_choc_gs_hash_serial_slow_helios.uf2` na OBIE połówki, każdą osobno
przez USB, z odłączonym TRRS. Usuń rezystor i przewody testowe. Odłącz USB od obu
połówek, połącz TRRS i dopiero podłącz USB do lewej. Sprawdź klawisze prawej.
Nie mieszaj tego firmware z normalnym gs_hash ani diagnostyką GPIO.

Sukces wskazuje na zależność problemu od warunków transmisji; nie identyfikuje
konkretnego uszkodzonego elementu. Niepowodzenie również nie dowodzi uszkodzenia
mikrokontrolera. Po teście można przywrócić `sofle_choc_gs_hash_helios.uf2` na
obie połówki, znów rozłączając TRRS wyłącznie bez zasilania.
