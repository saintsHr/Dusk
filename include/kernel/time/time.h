#ifndef DUSK_KERNEL_TIME_TIME_H
#define DUSK_KERNEL_TIME_TIME_H

#include "lib/std/stdint.h"

void time_init(void);
uint64_t time_get_elapsed_ms(void);
void time_sleep(uint64_t ms);

#endif
