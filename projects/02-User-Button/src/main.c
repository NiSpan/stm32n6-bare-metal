#include "stm32n6xx.h"
#include "delay.h"

// User Green LED - GPIOG PIN0
#define GREEN_LED_MODE          GPIO_MODER_MODE0    /* MODER Register position (2 bits) for PIN0. Initial value (11), use as Mask */
#define GREEN_LED_MODE_OUTPUT   GPIO_MODER_MODE0_0  /* Output Mode (2 bits - 01) */
#define GREEN_LED_OFF           GPIO_BSRR_BS0
#define GREEN_LED_ON            GPIO_BSRR_BR0
// User Blue LED - GPIOG PIN8
#define BLUE_LED_MODE           GPIO_MODER_MODE8    /* MODER Register position (2 bits) for PIN8. Initial value (11), use as Mask */
#define BLUE_LED_MODE_OUTPUT    GPIO_MODER_MODE8_0  /* Output Mode (2 bits - 01) */
#define BLUE_LED_OFF            GPIO_BSRR_BS8
#define BLUE_LED_ON             GPIO_BSRR_BR8
// User Red LED - GPIOG PIN10
#define RED_LED_MODE            GPIO_MODER_MODE10    /* MODER Register position (2 bits) for PIN10. Initial value (11), use as Mask */
#define RED_LED_MODE_OUTPUT     GPIO_MODER_MODE10_0  /* Output Mode (2 bits - 01) */
#define RED_LED_OFF             GPIO_BSRR_BS10
#define RED_LED_ON              GPIO_BSRR_BR10

// User Button
#define USER_BUTTON             GPIO_MODER_MODE13
#define USER_BUTTON_MODE_1      GPIO_MODER_MODE13_1  /* Mode 1 is (01) bits in the PIN position */
#define DELAY_CYCLES            150000

int main(void) {
    // Enable GPIOC and GPIOG peripherals
    RCC->AHB4ENR |= (RCC_AHB4ENR_GPIOCEN | RCC_AHB4ENR_GPIOGEN);

    // Var to hold a register value to modify
    // Read current MODER register value of GPIOG
    uint32_t moder = GPIOG->MODER;

    // Clear the LED Pin modes
    moder &= ~(GREEN_LED_MODE | BLUE_LED_MODE | RED_LED_MODE);
    
    // Set them as outputs
    moder |= (GREEN_LED_MODE_OUTPUT | BLUE_LED_MODE_OUTPUT | RED_LED_MODE_OUTPUT);
    GPIOG->MODER = moder;

    // Turn all LEDs off
    GPIOG->BSRR = (GREEN_LED_OFF | BLUE_LED_OFF | RED_LED_OFF);

    // Read current MODER register value of GPIOC
    moder = GPIOC->MODER;

    // Clear the User Button Pin
    moder &= ~(USER_BUTTON);

    // Nothing more to do, since input mode is (00)
    GPIOC->MODER = moder;

    // Set Pull-up/Pull down mode
    // According to board manual, button is logic 0 when not pressed
    // That means that is connected in pull down configuration

    // Read and clear it
    // The position is the same as MODER register
    GPIOC->PUPDR &= ~(USER_BUTTON);


    // The position is the same as MODER register and
    // the pull down mode is (01)
    GPIOC->PUPDR |=  (USER_BUTTON_MODE_1);

    while(1) {
        while((GPIOC->IDR >> 13UL ) == 1UL) {
            GPIOG->BSRR = RED_LED_ON;
            delay(DELAY_CYCLES);
            GPIOG->BSRR = RED_LED_OFF;
            GPIOG->BSRR = GREEN_LED_ON;
            delay(DELAY_CYCLES);
            GPIOG->BSRR = GREEN_LED_OFF;
            GPIOG->BSRR = BLUE_LED_ON;
            delay(DELAY_CYCLES);
            GPIOG->BSRR = BLUE_LED_OFF;
        }
    }

    return 0;
}
