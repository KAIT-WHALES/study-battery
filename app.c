#include "kernel_cfg.h"
#include "app.h"
#include <stdbool.h>
#include <stdint.h>

#include <spike/hub/battery.h>
#include <spike/hub/button.h>
#include <spike/hub/display.h>

typedef enum {
  MODE_VOLTAGE = 0, /* 電圧 [100mV単位] 例: 78 = 7.8V */
  MODE_CURRENT = 1, /* 電流 [10mA単位]  例: 12 = 120mA */
} display_mode_t;

static inline hub_button_t hub_buttons_pressed(hub_button_t buttons) {
  hub_button_t pressed;
  hub_button_is_pressed(&pressed);
  return pressed & buttons;
}

/* 押下エッジを検出したら true。離すまで待つ */
static bool button_edge(hub_button_t button) {
  if (hub_buttons_pressed(button) == 0) {
    return false;
  }
  while (hub_buttons_pressed(button) != 0) {
    dly_tsk(10 * 1000);
  }
  return true;
}

static void show_mode_label(display_mode_t mode) {
  hub_display_char(mode == MODE_VOLTAGE ? 'V' : 'A');
  dly_tsk(400 * 1000);
}

static void show_battery(display_mode_t mode) {
  int8_t value;

  if (mode == MODE_VOLTAGE) {
    /* 7800mV -> 78 */
    value = (int8_t)(hub_battery_get_voltage() / 100);
  } else {
    /* 120mA -> 12 */
    uint16_t ma = hub_battery_get_current();
    value = (int8_t)(ma / 10);
    if (value > 99) {
      value = 99;
    }
  }
  hub_display_number(value);
}

/* メインタスク(起動時にのみ関数コールされる) */
void main_task(intptr_t unused) {
  display_mode_t mode = MODE_VOLTAGE;

  dly_tsk(1 * 1000 * 1000);

  show_mode_label(mode);

  while (1) {
    if (button_edge(HUB_BUTTON_LEFT)) {
      mode = MODE_VOLTAGE;
      show_mode_label(mode);
    } else if (button_edge(HUB_BUTTON_RIGHT)) {
      mode = MODE_CURRENT;
      show_mode_label(mode);
    } else if (button_edge(HUB_BUTTON_CENTER)) {
      break;
    }

    show_battery(mode);
    dly_tsk(200 * 1000);
  }

  hub_display_off();
  ext_tsk();
}
