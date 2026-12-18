# Port Status (migration snapshot)

| Port | Source HEAD | Preserved | Host test present | Cross build config | Hardware-verified |
|---|---|---|---|---|---|
| stm32f103-bluepill | 18b800f409999e546b63848bfdacd9d35f6e902b | yes (full) | yes (`tests/host_test.c`) | Makefile+CMake+build.py | not claimed here |
| stm32f407-discovery | 8bd2bf872c8af80ecef8b5f3b67627746ace55f1 | yes (full) | yes | Makefile+CMake+build.py | not claimed here |
| rp2040-pico | 349ea58a0d3d9327b514769929f6a43b9ed1ebf5 | yes (full, incl. boot2/UF2) | yes | Makefile+build.py | not claimed here |
| samd21-zero | 8e9b657fc458a35a7b4d0802d36f5d1d3e26ec7f | yes (full) | yes | Makefile+CMake+build.py | not claimed here |
| nrf52840 | c27c2fd2ad8180685c02154bf441b8fda25909e5 | yes (full) | yes | Makefile+CMake+build.py | not claimed here |
| atmega328p-uno | 8ec268bbc6632be779ddd5cb32422040afd4d40e | yes (full) | yes | Makefile+CMake+build.py | not claimed here |

Evidence note: this migration did not execute on-target hardware tests. "Preserved" means source files were copied verbatim into `ports/<name>/`.
