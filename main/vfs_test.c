#include "ble_spp_component.h"
#include "console_manager.h"
#include "esp_log.h"
#include "freertos/task.h"
#include "sys/fcntl.h"
#include <stdio.h>
#include <string.h>

int ble_spp_console_write_function(const char *data, size_t size) {
  if (ble_spp_is_service_ready()) {
    ble_spp_printf("%.*s", size, data);
    return size;
  }
  return 0;
}

void app_main(void) {
  int i = 0; // Moved initialization here
  // Initialize Console Manager

  ESP_ERROR_CHECK(console_manager_init());
  ESP_ERROR_CHECK(console_manager_add_output(ble_spp_console_write_function));

  // Initialize BLE SPP Component
  ESP_ERROR_CHECK(ble_spp_component_init());

  printf("Hello from main app_main!\n");
  printf("Hello from main app_main!\n");
  printf("Hello from main app_main! %d\n", i);
  printf("Hello from main app_main!\n");
  printf("Hello from main app_main!\n");

  while (1) {
    printf("Test %d\n", i++);
    ESP_LOGI("MAIN", "TEST LOG");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
