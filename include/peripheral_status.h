#pragma once

#include <zephyr/kernel.h>
#include <zmk/ble.h>
#include <zmk/event_manager.h>

/* Battery level and connection state of every split peripheral. */
struct peripheral_status {
    uint8_t level[ZMK_SPLIT_BLE_PERIPHERAL_COUNT];
    bool connected[ZMK_SPLIT_BLE_PERIPHERAL_COUNT];
};

/*
 * State function for ZMK_DISPLAY_WIDGET_LISTENER. Returns the state of all peripherals, not just the
 * one in the event: the listener keeps only the latest state, so when two peripherals change before
 * the display thread runs, a per-event state would lose the first change.
 */
struct peripheral_status peripheral_status_get(const zmk_event_t *eh);
