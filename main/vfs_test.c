#include "console_manager.h"
#include "driver/uart.h"
#include "esp_console.h"
#include "esp_log.h"
#include "esp_vfs.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sys/fcntl.h"
#include <stdio.h>
#include <string.h>

void app_main(void) {
  int i = 0; // Moved initialization here
  // Initialize Console Manager

  ESP_ERROR_CHECK(console_manager_init());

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
