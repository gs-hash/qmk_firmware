# Diagnostyka roli i kierunku transmisji

Wersja gs_hash 57600 baud, pasywny odbiór oraz dwa wyjścia dla oscyloskopu.
Podczas RX rejestr OEOVER wymusza wyłączenie wyjścia GP1 niezależnie od kierunku
ustawionego przez PIO. Podczas TX przywracane jest odwrócone OE sterowane PIO.
Wymagany jeden rezystor 10 kΩ między GP1 i 3,3 V na wspólnej linii TRRS.

## Wgranie

Odłącz wszystkie USB i TRRS. Wgraj sofle_choc_gs_hash_serial_trace_helios.uf2
na obie połówki osobno. Odłącz USB, połącz TRRS i rezystor, podłącz USB tylko
do lewej. Nigdy nie podłączaj rezystora do RAW/5 V.

## Punkty diagnostyczne

Widok jak na zdjęciach IMG_9379 i IMG_9382: spód kontrolera, USB u góry.
Tym razem używamy dwóch PUSTYCH złotych otworów narożnych, nad lutowanymi pinami:

- prawy górny otwór = GP10: 3,3 V oznacza inicjalizację jako master, 0 V slave;
- lewy górny otwór = GP11: wysoki podczas obsługi wysyłania, niski w odbiorze.

GP11 oznacza fazę oprogramowania, nie wartość bitu ani niezależny pomiar
fizycznego włączenia wyjścia. Krótki narzut instrukcji nie jest odwzorowany
idealnie; sygnał pozostaje wysoki do opróżnienia FIFO i odczekania końca bajtu.
Niski GP10 sam w sobie nie dowodzi uruchomienia slave: także nieuruchomiony pin
może mieć niski poziom. Impulsy GP11 potwierdzają wykonanie ścieżki wysyłania.

Pozostałe punkty, licząc lutowane styki boczne: GP1 drugi po prawej,
GND drugi po lewej, 3,3 V czwarty po lewej.

Najpierw zmierz GP10 na obu połówkach względem GND. Z USB tylko po lewej
oczekujemy lewa HIGH, prawa LOW. Następnie CH1 do GP1, CH2 do GP11 PRAWEGO
Heliosa, masy tylko do GND. Sondy x10, DC, 1 V/div, 100 us/div; wyzwalanie
CH2 zboczem narastającym około 1,5 V. Zapisz przebieg i działanie klawiszy.
Jeżeli CH2 nie wyzwala, użyj Auto i wyzwalania CH1 zboczem opadającym.

To diagnostyka, nie zweryfikowana naprawa. Przywracanie: odłącz USB, usuń
rezystor, rozłącz TRRS, wgraj na obie połowy sofle_choc_gs_hash_helios.uf2.

```sh
PATH="$HOME/.local/share/qmk/bin:$PATH" qmk compile -kb sofle_choc -km gs_hash_serial_trace -e CONVERT_TO=helios
```
