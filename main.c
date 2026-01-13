#include <stdio.h>
#include "pico/stdlib.h"

int main() {
    stdio_init_all();
    while (true) {
        printf("Hello, Embarcatech WatchDogTimer! Running on pico_w (rp2040)\n");
        sleep_ms(1000);
    }
    return 0;
}
