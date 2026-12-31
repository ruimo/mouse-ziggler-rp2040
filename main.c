// Self-built mouse jiggler for a generic RP2040 USB-A mini board.
//
// What it does, in full:
//   * Presents itself as a USB HID mouse (and nothing else: no
//     keyboard, no serial port, no storage).
//   * Every 25-45 seconds (pseudo-random interval) it moves the
//     pointer 1 pixel right and, 150 ms later, 1 pixel back left.
//     Net movement is zero. It never sends clicks or wheel events.
//   * Pressing the BOOT button toggles jiggling on/off, so it can be
//     paused without unplugging. The on-board LED (GP25, if wired)
//     is lit while jiggling is enabled and dark while paused.
//
// That is the entire firmware. There is no other input, output, or
// communication of any kind.

#include <stdint.h>
#include <stdbool.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/structs/ioqspi.h"
#include "hardware/structs/sio.h"
#include "hardware/sync.h"
#include "bsp/board.h"
#include "tusb.h"

#define LED_PIN 25

#define FIRST_JIGGLE_MS 5000u   // first move 5 s after plug-in, for checking
#define MIN_INTERVAL_MS 25000u
#define MAX_INTERVAL_MS 45000u
#define RETURN_DELAY_MS 150u    // time before moving back

static uint32_t rng_state = 0x9E3779B9u;

static uint32_t rng_next(void) {
    // xorshift32; only used to vary the interval a little.
    uint32_t x = rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng_state = x;
    return x;
}

static uint32_t next_interval_ms(void) {
    return MIN_INTERVAL_MS +
           rng_next() % (MAX_INTERVAL_MS - MIN_INTERVAL_MS + 1);
}

// Read the BOOTSEL button. On RP2040 boards it pulls QSPI_SS low.
// Standard technique from the Raspberry Pi pico-examples "button"
// example; must run from RAM with interrupts off while CS is driven.
static bool __no_inline_not_in_flash_func(get_bootsel_button)(void) {
    const uint CS_PIN_INDEX = 1;
    uint32_t flags = save_and_disable_interrupts();

    hw_write_masked(&ioqspi_hw->io[CS_PIN_INDEX].ctrl,
                    GPIO_OVERRIDE_LOW << IO_QSPI_GPIO_QSPI_SS_CTRL_OEOVER_LSB,
                    IO_QSPI_GPIO_QSPI_SS_CTRL_OEOVER_BITS);
    for (volatile int i = 0; i < 1000; ++i) {
        ;
    }
    bool pressed = !(sio_hw->gpio_hi_in & (1u << CS_PIN_INDEX));

    hw_write_masked(&ioqspi_hw->io[CS_PIN_INDEX].ctrl,
                    GPIO_OVERRIDE_NORMAL << IO_QSPI_GPIO_QSPI_SS_CTRL_OEOVER_LSB,
                    IO_QSPI_GPIO_QSPI_SS_CTRL_OEOVER_BITS);
    restore_interrupts(flags);
    return pressed;
}

int main(void) {
    board_init();
    tusb_init();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 1);

    bool enabled = true;
    bool return_pending = false;
    uint32_t now = to_ms_since_boot(get_absolute_time());
    uint32_t next_jiggle_at = now + FIRST_JIGGLE_MS;
    uint32_t return_at = 0;

    // BOOT button debounce / edge detection.
    uint32_t last_button_poll = now;
    int button_stable_count = 0;
    bool button_was_pressed = false;
    // Ignore the button for the first 2 s (it may still be held from
    // flashing), and require it to be seen released before a press
    // counts.
    bool button_armed = false;

    while (true) {
        tud_task();
        now = to_ms_since_boot(get_absolute_time());

        // --- BOOT button: toggle enabled/paused -------------------
        if (now - last_button_poll >= 50) {
            last_button_poll = now;
            bool pressed = get_bootsel_button();
            if (now > 2000 && !pressed) {
                button_armed = true;
            }
            if (button_armed && pressed != button_was_pressed) {
                if (++button_stable_count >= 3) {
                    button_stable_count = 0;
                    button_was_pressed = pressed;
                    if (pressed) {
                        enabled = !enabled;
                        gpio_put(LED_PIN, enabled ? 1 : 0);
                        if (enabled) {
                            next_jiggle_at = now + FIRST_JIGGLE_MS;
                        }
                        return_pending = false;
                    }
                }
            } else {
                button_stable_count = 0;
            }
        }

        if (!enabled || !tud_mounted()) {
            continue;
        }

        // --- Jiggle: +1 px, then -1 px shortly after --------------
        if (return_pending) {
            if ((int32_t)(now - return_at) >= 0 && tud_hid_ready()) {
                tud_hid_mouse_report(0, 0, -1, 0, 0, 0);
                return_pending = false;
                next_jiggle_at = now + next_interval_ms();
            }
        } else if ((int32_t)(now - next_jiggle_at) >= 0 && tud_hid_ready()) {
            tud_hid_mouse_report(0, 0, 1, 0, 0, 0);
            return_pending = true;
            return_at = now + RETURN_DELAY_MS;
        }
    }
}
