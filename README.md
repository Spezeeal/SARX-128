# SARX-128 (C)

Implementasi sederhana SARX-128 (sponge-based stream cipher) dalam C, dengan permutasi internal berbasis Speck128.

## Struktur

- `sarx128.c` / `sarx128.h` — core SARX-128 (sponge + keystream)
- `speck128.c` / `speck128.h` — Speck128 (dipakai sebagai permutasi internal)
- `test/main.c` — contoh program untuk generate keystream dan print hex

## Build & Run

### GCC/Clang (Linux/macOS/WSL)

```sh
cc -std=c11 -O2 -Wall -Wextra -I. test/main.c sarx128.c speck128.c -o sarx128_test
./sarx128_test
```

### Windows (MinGW)

```powershell
gcc -std=c11 -O2 -Wall -Wextra -I. test/main.c sarx128.c speck128.c -o sarx128_test.exe
.\sarx128_test.exe
```

### Makefile (opsional)

```sh
make
make test
```

## Publikasi

Rujukan publikasi terkait:

- https://doi.org/10.1109/ICCED68324.2025.11324550

## Catatan

- Project ini untuk kebutuhan belajar/riset; belum diaudit keamanan maupun side-channel.
- Test saat ini hanya mencetak output (belum ada assertion test vector resmi).
