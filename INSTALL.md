# Project Setup:

To run the project: 

```
cmake -S . -B build -G Ninja
cmake --build build
```

### 1. Setup on Windows

1. **Install MSYS2**:

    1. Go to [msys2.org](https://www.msys2.org/).
    1. Download and install MSYS2.
    1. Open MYSYS2 UCRT64 terminal.

1. **Update MSYS2**:

    1. In the UCRT64 terminal, run:

        ```
        pacman -Syu
        ```

        **IMPORTANT:** If it asks to close the terminal, run the same command again after closing it.

1. **Install GCC and SDL3**:

    1. In the UCRT64 terminal, run:

        ```
        pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sdl3 mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
        ```
