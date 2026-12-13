# Raport odbioru QMK

Rozszerza gs_hash_serial_trace: zachowuje 57600 baud, wymuszenie wyłączenia
wyjścia podczas odbioru oraz markery GP10/GP11. Wymaga jednego rezystora
10 kΩ między GP1 i 3,3 V. Zlicza odebrane bajty, timeouty, przerwania błędów
ramki/break oraz wyniki odbioru potwierdzenia transakcji. W ścieżce komunikacji
nie wykonuje drukowania, tylko zapisuje liczniki.

Wgraj sofle_choc_gs_hash_rx_log_helios.uf2 na obie połówki osobno, bez TRRS.
Odłącz wszystkie USB, połącz TRRS i rezystor jak przy poprzednim teście,
następnie podłącz USB tylko do PRAWEJ. Poczekaj kilka sekund.
Otwórz pusty dokument w edytorze (nie terminal), wyłącz Caps Lock i naciśnij
dowolny klawisz rzędu liczbowego na stronie podłączonej do USB.
Nie używaj kombinacji z modyfikatorami. Układ hosta: US lub polski programisty.

Raport ma trzy linie:

- id/expected/received/valid: ostatnia próba potwierdzenia. Bajty szesnastkowe.
  valid=0 oznacza brak pełnego potwierdzenia; received=FF jest wtedy wartością
  początkową, nie dowodem odebrania FF.
- attempts/ok/bad/missing: próby oraz potwierdzenia poprawne, błędne i brakujące.
- rxbytes/timeouts/frameirqs/lastbyte: odbiór sterownika. frameirqs obejmuje
  błędy ramki i break, także podczas rozruchu. Liczniki narastają od restartu.

Zrób dwa raporty w odstępie kilku sekund. Podczas wpisywania raportu obsługa
master chwilowo czeka, dlatego analiza dotyczy przede wszystkim pierwszego
raportu oraz dominującej tendencji, a nie pojedynczych nowych błędów.
Pozostałe klawisze pozostają zgodne z gs_hash; rząd liczbowy wypisuje raport.

Przywrócenie: odłącz USB, usuń rezystor, rozłącz TRRS i wgraj normalny
sofle_choc_gs_hash_helios.uf2 na obie połówki.

```sh
PATH="$HOME/.local/share/qmk/bin:$PATH" qmk compile -kb sofle_choc -km gs_hash_rx_log -e CONVERT_TO=helios
```
