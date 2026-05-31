# ObjektinisProgPreliminary

Programa nuskaito tekstinį failą ir generuoja tris išvesties failus.

## Failai

| Failas | Aprašas |
|---|---|
| `main.cpp` | Pagrindinė logika |
| `mylib.cpp` / `mylib.h` | Pagalbinės funkcijos (`getFile`, `clean`) |

## Paleidimas

```bash
cmake -B build -S .
cmake --build build
./build/programa
```

Programa paprašys įvesti failo pavadinimą.

## Išvestis

**`zodziai.txt`** — žodžiai pasikartojantys daugiau nei 1 kartą su skaičiumi:
```
miestas: 2
vilnius: 3
```

**`kryzmineNuoroda.txt`** — cross-reference: kuriose eilutėse kiekvienas dažnas žodis pasitaikė:
```
miestas: 2, 5
vilnius: 1, 3, 7
```

**`url.txt`** — visi rasti URL (pilni ir sutrumpinti):
```
https://www.vu.lt/
www.vilnius.lt
vu.lt
```

## Pastabos

- Skyrybos ženklai ignoruojami, žodžiai palyginami mažosiomis raidėmis.
- URL atpažįstami pagal protokolą (`https?://`), `www.` prefiksą arba žinomus TLD (`.lt`, `.com`, `.org` ir kt.).