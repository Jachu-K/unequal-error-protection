# unequal-error-protection

Nierównomierna ochrona danych pomiarowych (C++20, CMake, doctest).

## Budowanie
```bash
cmake -S . -B build
cmake --build build
./build/tests
./build/app
```

## Uruchomienie
```bash
./build/app                     # sinus 1000 probek, p = 0.05
./build/app plik.csv 0.1 42     # wlasny plik, prawdopodobienstwo bledu bitu, seed
```
Program przepuszcza kazda probke przez 9 strategii (kod starszej i mlodszej polowki: brak / Hamming / x3) i wypisuje liczbe zlych probek oraz sredni blad.