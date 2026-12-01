#include "delay.h"

void delay(int ticks) {
    int counter = 0;
    while (counter < ticks) {
        counter++;
    }
}
