# 01-intro-blink

Bring-up of the STM32N657 from nothing: startup code, linker script, trimmed CMSIS headers, a CMake build, and blinking the three user LEDs (PG0, PG8, PG10). The program runs from RAM, loaded by the debugger (dev boot).

## Build

From the repository root, build the shared image and start a shell.

```sh
docker compose build  # once for all examples
docker compose run --rm stm32-dev
```

Inside the container, enter this example and build it.

```sh
cd projects/01-intro-blink
cmake -S . -B build
cmake --build build
```

The output is `build/app.elf` in this example.
