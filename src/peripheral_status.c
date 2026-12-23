#include <peripheral_status.h>

#include <zmk/events/battery_state_changed.h>
#include <zmk/events/split_central_status_changed.h>

static struct peripheral_status status;

struct peripheral_status peripheral_status_get(const zmk_event_t *eh) {
    if (eh != NULL) {
        const struct zmk_peripheral_battery_state_changed *battery =
            as_zmk_peripheral_battery_state_changed(eh);
        if (battery != NULL && battery->source < ZMK_SPLIT_BLE_PERIPHERAL_COUNT) {
            status.level[battery->source] = battery->state_of_charge;
        }

        const struct zmk_split_central_status_changed *connection =
            as_zmk_split_central_status_changed(eh);
        if (connection != NULL && connection->slot < ZMK_SPLIT_BLE_PERIPHERAL_COUNT) {
            status.connected[connection->slot] = connection->connected;
        }
    }

    return status;
}

/* Widget listeners ignore events until the display is initialized, so track those here. */
static int peripheral_status_listener(const zmk_event_t *eh) {
    peripheral_status_get(eh);
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(peripheral_status, peripheral_status_listener);
ZMK_SUBSCRIPTION(peripheral_status, zmk_peripheral_battery_state_changed);
ZMK_SUBSCRIPTION(peripheral_status, zmk_split_central_status_changed);
