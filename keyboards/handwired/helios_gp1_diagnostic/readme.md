# Diagnostyka GP1 na Heliosie zamontowanym w Sofle Choc

Osobny firmware do testowania jednej połowy przez USB, bez kabla TRRS.
Nie używa komunikacji split, RGB, OLED ani enkoderów. Nie zmienia keymapy
`sofle_choc/gs_hash`. Ten sam plik UF2 obsługuje obie połówki osobno.

## Kompilacja

```sh
PATH="$HOME/.local/share/qmk/bin:$PATH" qmk compile -kb handwired/helios_gp1_diagnostic -km default -e CONVERT_TO=helios
```

Plik wynikowy: `handwired_helios_gp1_diagnostic_default_helios.uf2` w katalogu głównym repozytorium.

## Przygotowanie i obsługa

1. Odłącz USB od obu połówek, następnie odłącz TRRS. TRRS pozostaje odłączony
   podczas całej diagnostyki, także jeśli tylko jedna połowa ma firmware testowy.
2. Podłącz przez USB badaną połowę. Przytrzymaj jej RESET ponad 500 ms i puść,
   aby otworzyć bootloader RPI-RP2. Skopiuj na ten dysk diagnostyczny UF2.
3. Otwórz pusty dokument w edytorze tekstu, NIE terminal. Wyłącz Caps Lock,
   używaj układu US lub polskiego programisty. Raporty wpisuje sama klawiatura.
4. Naciśnij dowolny klawisz poza górnym rzędem liczbowym. Otrzymasz
   `GP1 INPUT READ 0` lub `GP1 INPUT READ 1`. Bez rezystora wynik wejścia jest
   nieokreślony i nie świadczy o uszkodzeniu.

Każde naciśnięcie klawisza w górnym rzędzie zmienia tryb:

`INPUT → LOW → HIGH → INPUT`

W INPUT pin jest wejściem bez wewnętrznego podciągania. LOW wystawia logiczne 0,
HIGH logiczne 1. Pozostałe klawisze tylko wypisują aktualny tryb i odczyt GPIO.
Odłączenie i ponowne podłączenie USB zawsze przywraca INPUT. Tryby wyjściowe
pozostają aktywne do następnej zmiany trybu lub odłączenia zasilania.

## Punkty na prawej połowie ze zdjęcia IMG_9379

Widok spodu Heliosa, USB u góry. Licz wyłącznie przylutowane styki boczne;
pomijaj puste złote otwory w górnych narożnikach.

- GP1 (D2 w QMK): prawy rząd, drugi przylutowany styk od góry, przy klawiszu 6.
- GND: lewy rząd, drugi przylutowany styk od góry.
- 3,3 V: lewy rząd, czwarty przylutowany styk od góry.
- RAW/5 V: lewy rząd, pierwszy przylutowany styk od góry — NIE używaj do
  podciągania GP1.

Na drugiej połowie najpierw potwierdź orientację kontrolera; nie przenoś stron
lewa/prawa z tego opisu, jeśli widzisz stronę z elementami zamiast spodu.

## Test wyjścia multimetrem

Na początek bez rezystora. Multimetr: napięcie stałe V DC, czarna sonda GND,
czerwona GP1. Nie używaj pomiaru oporu na zasilonej płytce.

1. Po starcie naciśnij klawisz górnego rzędu: raport LOW. Oczekuj napięcia
   bliskiego 0 V i READ 0.
2. Naciśnij jeszcze raz: raport HIGH. Oczekuj napięcia bliskiego napięciu szyny
   3,3 V (wcześniej zmierzono 3,26 V) i READ 1.
3. Naciśnij jeszcze raz, aby wrócić do INPUT.

Zapisz faktyczne napięcia i raporty, nie tylko ocenę działa/nie działa.

## Test wejścia rezystorem 10 kΩ

Przepinaj rezystor przy odłączonym USB. Po każdym podłączeniu USB firmware
zaczyna w INPUT. Rezystor ogranicza prąd również przy przypadkowym wybraniu
trybu wyjściowego, ale nie zastępuje ostrożności przy dotykaniu sąsiednich pinów.

1. Połącz GP1 — rezystor 10 kΩ — GND. Podłącz USB i naciśnij klawisz spoza
   górnego rzędu: oczekuj `GP1 INPUT READ 0`. Zmierz napięcie GP1 względem GND.
2. Odłącz USB. Przełóż koniec rezystora z GND na **3,3 V**, pozostawiając drugi
   koniec na GP1. Podłącz USB i naciśnij klawisz spoza górnego rzędu:
   oczekuj `GP1 INPUT READ 1`. Zmierz napięcie GP1 względem GND.
3. Odłącz USB i usuń rezystor.

Nie podłączaj GP1 do RAW/5 V. Nie zwieraj go bezpośrednio do szyn zasilania.
Jeżeli stan/napięcie nie zgadza się z oczekiwaniem, zapisz wyniki do analizy.
Test jest wykonywany w układzie: wpływ elementów płytki i lutów trzeba uwzględnić
przed uznaniem samego mikrokontrolera za uszkodzony. Prawidłowy test statyczny
nie wyklucza usterki ujawniającej się dopiero podczas szybkiej transmisji.

## Przywrócenie normalnego firmware

Przy odłączonym TRRS wejdź ponownie w bootloader i wgraj istniejący plik
`sofle_choc_gs_hash_helios.uf2` z katalogu głównego repozytorium albo zbuduj
aktualny `sofle_choc:gs_hash` z `CONVERT_TO=helios`.
Zrób to na każdej połowie, na którą trafiła diagnostyka. Dopiero po przywróceniu
normalnego firmware i odłączeniu wszystkich USB ponownie połącz TRRS.

## Źródła przypisania pinów

- [Projekt Heliosa](https://github.com/0xCB-dev/0xCB-Helios/blob/main/rev1.0/helios.kicad_pcb)
- [Projekt Sofle Choc](https://github.com/josefadamcik/SofleKeyboard/blob/master/Sofle_Choc/PCB/SofleKeyboard.kicad_pcb)
- Lokalny `platforms/chibios/converters/promicro_to_rp2040_ce/_pin_defs.h`:
  konwerter Heliosa używa tej mapy, w której D2 = GP1.
