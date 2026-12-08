# 02-User-Button

This example builds on [01-intro-blink](../01-intro-blink) by adding a GPIO input on the NUCLEO-N657X0-Q. Hold the blue user button (B1) to cycle through the red, green, and blue LEDs. Release it and the current cycle finishes, leaving all three LEDs off.

## How it works

- [`main.c`](src/main.c) enables the GPIOC and GPIOG clocks, then configures PC13 as an input with an internal pull-down. The button reads high when pressed and low when released. [Board user manual, §7.9](https://www.st.com/resource/en/user_manual/um3417-stm32n6-nucleo144-board-mb1940-stmicroelectronics.pdf#page=24)
- The LED outputs are PG10 (red), PG0 (green), and PG8 (blue). They are active-low, so a `GPIOG->BSRR` reset write drives the pin low to turn an LED on, and a set write drives it high to turn the LED off. [Board user manual, §7.8](https://www.st.com/resource/en/user_manual/um3417-stm32n6-nucleo144-board-mb1940-stmicroelectronics.pdf#page=23)
- The loop polls `GPIOC->IDR` before each full color cycle. Each LED stays on for a busy-wait of 150,000 loop iterations in [`delay.c`](src/delay.c). The duration depends on the CPU clock and compiler settings.

## Build

From the repository root, build the shared image and start a shell.

```sh
docker compose build  # once for all examples
docker compose run --rm stm32-dev
```

Inside the container, enter this example and build it.

```sh
cd projects/02-User-Button
cmake -S . -B build
cmake --build build
```

The output is `build/app.elf` in this example.

## Run

Connect the board through the ST-LINK USB port (CN10). Set `BOOT1` high and reset the board to enter [development boot](<../../docs/02 - The boot process.md#boot-modes>). Load `build/app.elf` into RAM through GDB with OpenOCD, then continue execution. [Loading and debugging](<../../docs/10 - Loading and debugging.md#loading>)
