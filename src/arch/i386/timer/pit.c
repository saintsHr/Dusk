#include "arch/i386/timer/pit.h"

#include "arch/i386/interrupts/irq/irq.h"
#include "arch/i386/interrupts/pic/pic.h"
#include "lib/io/io.h"
#include "lib/std/stdint.h"

#define PIT_FREQUENCY 1193182 // Hz

#define PIT_PORT_CHANNEL_0 0x40
#define PIT_PORT_CHANNEL_1 0x41
#define PIT_PORT_CHANNEL_2 0x42
#define PIT_PORT_COMMAND 0x43

/*
 * Value: 00110100
 *
 * (7-6) Select Channel:   00 (Channel 0)
 * (5-4) Access Mode:      11 (LSB & MSB)
 * (3-1) Operating Mode:  010 (Rate generator)
 * (0)   BCD/Binary Mode:   0 (16-bit Binary)
 */
#define PIT_COMMAND_BYTE 0b00110100

static usize_t current_frequency_ = 0;
static volatile uint64_t ticks_ = 0;

static uint16_t calculate_divisor(usize_t frequency);
static void pit_tick(interrupt_context_t *ctx);

void pit_init(usize_t frequency) {
    ticks_ = 0;
    current_frequency_ = 0;

    irq_install_routine(0, pit_tick);

    io_outb(PIT_PORT_COMMAND, PIT_COMMAND_BYTE);
    pit_set_frequency(frequency);

    pic_unmask(0);
}

void pit_set_frequency(usize_t frequency) {
    if (frequency == 0) return;

    uint16_t div = calculate_divisor(frequency);

    uint8_t div_msb = (uint8_t)(div >> 8);
    uint8_t div_lsb = (uint8_t)(div & 0x00FF);

    io_outb(PIT_PORT_CHANNEL_0, div_lsb);
    io_outb(PIT_PORT_CHANNEL_0, div_msb);

    current_frequency_ = PIT_FREQUENCY / div;
}

usize_t pit_get_frequency(void) {
    return current_frequency_;
}

uint64_t pit_get_ticks(void) {
    uint64_t ticks;
    uint32_t flags;

    __asm__ volatile (
        "pushfl\n"
        "popl %0\n"
        "cli"
        : "=r"(flags)
        :
        : "memory"
    );

    ticks = ticks_;

    if (flags & (1 << 9)) {
        __asm__ volatile ("sti" ::: "memory");
    }

    return ticks;
}

static uint16_t calculate_divisor(usize_t frequency) {
    if (frequency == 0) return 0;
    return PIT_FREQUENCY / frequency;
}

static void pit_tick(interrupt_context_t *ctx) {
    (void)ctx;
    ticks_++;
}
