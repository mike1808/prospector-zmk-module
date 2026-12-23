#include "battery_label.h"

#include <stdio.h>
#include <zmk/display.h>
#include <zmk/battery.h>
#include <zmk/ble.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/split_central_status_changed.h>
#include <peripheral_status.h>
#include <zmk/event_manager.h>

#include <fonts.h>

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

static void update_label_text(lv_obj_t *label, const struct peripheral_status *status) {
    static char buf[32];
    char *ptr = buf;

    for (int i = 0; i < ZMK_SPLIT_BLE_PERIPHERAL_COUNT; i++) {
        if (i > 0) {
            *ptr++ = '/';
        }
        if (status->connected[i]) {
            ptr += snprintf(ptr, sizeof(buf) - (ptr - buf), "%d", status->level[i]);
        } else {
            *ptr++ = '-';
        }
    }
    *ptr = '\0';

    lv_label_set_text(label, buf);
}

static void battery_label_update_cb(struct peripheral_status status) {
    struct zmk_widget_battery_label *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        update_label_text(widget->obj, &status);
    }
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_battery_label, struct peripheral_status,
                            battery_label_update_cb, peripheral_status_get);
ZMK_SUBSCRIPTION(widget_battery_label, zmk_peripheral_battery_state_changed);
ZMK_SUBSCRIPTION(widget_battery_label, zmk_split_central_status_changed);

int zmk_widget_battery_label_init(struct zmk_widget_battery_label *widget, lv_obj_t *parent) {
    widget->obj = lv_label_create(parent);

    lv_obj_set_style_text_font(widget->obj, &FR_Regular_30, 0);
    lv_obj_set_style_text_letter_space(widget->obj, -1, 0);
    lv_obj_set_style_text_color(widget->obj, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(widget->obj, LV_OPA_TRANSP, 0);

    sys_slist_append(&widgets, &widget->node);

    widget_battery_label_init();

    return 0;
}

lv_obj_t *zmk_widget_battery_label_obj(struct zmk_widget_battery_label *widget) {
    return widget->obj;
}
