# Žodžių skaičiuoklė

Programa nuskaito tekstinį failą ir generuoja tris išvesties failus.

## Failai

| Failas | Aprašas |
|---|---|
| `main.cpp` | Pagrindinė logika |
| `mylib.cpp` / `mylib.h` | Pagalbinės funkcijos (`getFile`, `clean`, `loadTlds`) |
| `tlds.txt` | IANA TLD sąrašas (1286 įrašai, 2026-05-31) |

## Priklausomybės

- **ICU** (International Components for Unicode) — Unicode-teisingas žodžių apdorojimas

**Windows (vcpkg):**
```bash
vcpkg install icu
```

**Ubuntu/Debian:**
```bash
sudo apt install libicu-dev
```

**MSYS2:**
```bash
pacman -S mingw-w64-x86_64-icu
```

## Paleidimas

**Windows (vcpkg):**
```bash
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build
./build/programa
```

**Linux / MSYS2:**
```bash
cmake -B build -S .
cmake --build build
./build/programa
```

Programa paprašys įvesti failo pavadinimą. `tlds.txt` turi būti tame pačiame kataloge kaip exe.

## Išvestis

**`zodziai.txt`** — žodžiai pasikartojantys daugiau nei 1 kartą:
```
miestas: 2
vilnius: 3
```

**`kryzmineNuoroda.txt`** — kuriose eilutėse kiekvienas dažnas žodis pasitaikė:
```
miestas: 2, 5
vilnius: 1, 3, 7
```

**`url.txt`** — visi rasti URL:
```
https://www.vu.lt/
www.vilnius.lt
vu.lt
amazon.co.uk
```

## Pastabos

- Žodžiai lyginami mažosiomis raidėmis naudojant ICU — lietuviškos, kirilicos ir kitos Unicode raidės apdorojamos teisingai.
- URL atpažįstami pagal protokolą (`https?://`), `www.` prefiksą arba IANA TLD sąrašą, įskaitant daugiapakopius domenus (`amazon.co.uk`).
- Jei `tlds.txt` nerastas, programa naudoja atsarginį TLD sąrašą.
