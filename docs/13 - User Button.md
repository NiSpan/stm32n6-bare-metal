In the [blinky example](<12 - Blinky Program.md>), I used GPIO pins as outputs. This time I add an input. Holding the blue user button (B1) cycles through the red, green, and blue LEDs one at a time.

## Configure PC13 as an input

On the NUCLEO-N657X0-Q, B1 is connected to PC13 (pin 13 on GPIO port C). It reads high when pressed and low when released. I enable the internal pull-down to bias the input low when the button is idle. [Board user manual, §7.9](https://www.st.com/resource/en/user_manual/um3417-stm32n6-nucleo144-board-mb1940-stmicroelectronics.pdf#page=24)

I added the GPIOC definitions to my trimmed `stm32n657xx.h`. As in the previous example, I use the secure peripheral address in development boot. For GPIOC that is `0x56020800` (`AHB4PERIPH_BASE_S + 0x0800`). Its clock enable, `GPIOCEN`, is bit 2 of `RCC_AHB4ENR`.

Both `MODER` and `PUPDR` use two bits per pin, so the field for PC13 is bits 27:26 in both registers. I clear the `MODER` field to select input mode (`00`), then set the `PUPDR` field to pull-down (`10`). The code reuses the `MODER` masks for both registers because the fields line up. [STM32N6 reference manual, GPIO registers](https://www.st.com/resource/en/reference_manual/rm0486-stm32n647657xx-armbased-32bit-mcus-stmicroelectronics.pdf#page=794)

```c
RCC->AHB4ENR |= RCC_AHB4ENR_GPIOCEN | RCC_AHB4ENR_GPIOGEN;

GPIOC->MODER &= ~GPIO_MODER_MODE13;    // 00: input
GPIOC->PUPDR &= ~GPIO_MODER_MODE13;    // Clear bits 27:26
GPIOC->PUPDR |= GPIO_MODER_MODE13_1;   // 10: pull-down
```

## Read the button and cycle the LEDs

The input data register (`IDR`) is already in `GPIO_TypeDef` at offset `0x10`. It uses one bit per pin, so PC13 is bit 13. In this example I check for a press with `(GPIOC->IDR >> 13UL) == 1UL`. The shift moves bit 13 to bit 0, and the equality also checks that the original bits above 13 are zero. To test PC13 on its own, I could use `(GPIOC->IDR & (1UL << 13)) != 0`.

I configure the three LED pins as outputs and turn them off at startup, using `BSRR` as before. When the loop sees a press, it turns on red, green, and blue in order, turning each LED off before moving to the next. Each LED uses the same busy-wait of 150,000 loop iterations. The code checks the button again after blue turns off, so releasing it mid-cycle lets that cycle finish.

The full example is in [02-User-Button](../projects/02-User-Button).
