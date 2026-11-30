# unequal-error-protection

Nierównomierna ochrona danych pomiarowych (C++20, CMake, doctest).

Każda 8-bitowa próbka jest dzielona na dwie połówki po 4 bity: starszą (`a`) i młodszą (`b`).
Błąd w starszej połówce zmienia wartość próbki nawet o 128, a w młodszej najwyżej o 15,
więc opłaca się chronić `a` mocniejszym kodem niż `b`. Program porównuje wszystkie
kombinacje kodów pod względem kosztu (liczby wysłanych bitów) i jakości (błędu po odbiorze).

## Budowanie
```bash
cmake -S . -B build
cmake --build build
./build/tests        # testy jednostkowe
```

## Uruchomienie

### Symulacja
```bash
./build/app                       # sinus 1000 próbek -> samples.csv -> symulacja, p = 0.05
./build/app plik.csv              # symulacja na próbkach z pliku, p = 0.05
./build/app plik.csv 0.1 42       # własne p (prawdopodobieństwo przekłamania bitu) i seed
```

Program przepuszcza każdą próbkę przez 9 strategii i wypisuje tabelę:

| Kolumna      | Znaczenie                                                       |
|--------------|-----------------------------------------------------------------|
| `a`, `b`     | kod użyty dla starszej i młodszej połówki (brak / Hamming / x3) |
| `bity`       | długość ramki, czyli ile bitów kosztuje wysłanie jednej próbki  |
| `zle probki` | ile próbek odebrano z błędem                                    |
| `sr. blad`   | średnia wartość \|wysłana − odebrana\|                          |


### Generowanie plików z próbkami
```bash
./build/app gen sine  sinus.csv 500 20    # sinus: liczba próbek, okres
./build/app gen saw   pila.csv  300 16    # piła: liczba próbek, okres
./build/app gen noise szum.csv  200 7     # szum: liczba próbek, seed
./build/app --help                        # lista komend
```

Domyślnie: 1000 próbek, okres 50, seed 674201.

### Format pliku CSV
W pierwszej linii jest liczba próbek, potem po jednej wartości 0–255 w każdej linii:
```
5
0
64
128
200
255
```
Plik z błędami (zła liczba próbek, wartość spoza 0–255, coś, co nie jest liczbą)
kończy program z komunikatem wskazującym numer próbki.

## Jak to działa
```
próbka → split → encode(a), encode(b) → buildFrame → kanał → splitFrame → decode → join
```

| Kod                | Bity na połówkę | Co poprawia            |
|--------------------|-----------------|------------------------|
| brak               | 4               | nic                    |
| Hamming (7,4)      | 7               | 1 błąd w słowie        |
| x3 (powtórzeniowy) | 12              | 1 błąd w każdej trójce |

Kanał odwraca każdy bit niezależnie z prawdopodobieństwem `p`.
Wszystkie elementy losowe korzystają z `std::mt19937` i jednego seeda.

## Struktura
| Plik                    | Zawartość                                               |
|-------------------------|---------------------------------------------------------|
| `signal_io`             | generowanie sygnałów, zapis i odczyt CSV                |
| `sample`                | podział próbki na połówki, złożenie, błąd               |
| `bits`                  | liczba ↔ wektor bitów                                   |
| `hamming`, `repetition` | kody Hamminga (7,4) i x3                                |
| `codes`                 | wspólny interfejs: `encode`, `decode`, `length`, `cost` |
| `frame`                 | sklejanie i cięcie ramki                                |
| `channel`               | symulacja zakłóceń                                      |
| `transmit`              | przejście jednej próbki przez cały tor                  |
| `random`                | generatory liczb losowych z jednego seeda               |