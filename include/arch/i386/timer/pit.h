#ifndef DUSK_ARCH_I386_TIMER_PIT_H
#define DUSK_ARCH_I386_TIMER_PIT_H

#include "lib/std/stdint.h"

void pit_init(usize_t frequency);

void pit_set_frequency(usize_t frequency);
usize_t pit_get_frequency(void);

uint64_t pit_get_ticks(void);

#endif
