extern "C" {
#include "wifi_handler.h"
}
#include "espectre_handler.h"

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

extern "C" void app_main() {
  espectre_init();
  prepare_wifi();
  if (!espectre_setup()) {
    return;
  }

  start_wifi();

  while (true) {
    espectre_loop();
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
