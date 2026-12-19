#include "kernel/time/time.h"
#include "arch/i386/timer/pit.h"

#define TIME_FREQUENCY 1000

void time_init(void) {
    pit_init(TIME_FREQUENCY);
}

uint64_t time_get_elapsed_ms(void) {
    return (pit_get_ticks() * 1000) / pit_get_frequency();
}

void time_sleep(uint64_t ms) {
    uint64_t target = time_get_elapsed_ms() + ms;

    while (1) {
        __asm__ volatile ("cli" ::: "memory");

        if (time_get_elapsed_ms() >= target) {
            __asm__ volatile ("sti" ::: "memory");
            break;
        }

        __asm__ volatile (
            "sti\n"
            "hlt"
            ::: "memory"
        );
    }
}
