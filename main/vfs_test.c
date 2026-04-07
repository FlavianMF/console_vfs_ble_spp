#include "driver/uart.h"
#include "esp_console.h" // For esp_console_repl_init, etc. just in case
#include "esp_log.h"
#include "esp_vfs.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "sys/fcntl.h"
#include <stdio.h>
#include <string.h>

// Define the UART port to use for console output
#define CONSOLE_UART_NUM UART_NUM_0

static int s_custom_vfs_write(int fd, const void *data, size_t size) {
  // Print custom prefix
  uart_write_bytes(CONSOLE_UART_NUM,
                   "CAVEMAN SAYS: ", strlen("CAVEMAN SAYS: "));
  // Write original data
  uart_write_bytes(CONSOLE_UART_NUM, (const char *)data, size);
  return size;
}

static int s_custom_vfs_open(const char *path, int flags, int mode) {
  // Just return a dummy file descriptor. In a real scenario, this would manage
  // resources. We are simulating a file descriptor that we can write to.
  return 100; // Arbitrary file descriptor
}

static int s_custom_vfs_close(int fd) {
  // Do nothing for this simple example
  return 0;
}

void app_main(void) {
  // 1. Initialize UART driver
  uart_config_t uart_config = {
      .baud_rate = 115200,
      .data_bits = UART_DATA_8_BITS,
      .parity = UART_PARITY_DISABLE,
      .stop_bits = UART_STOP_BITS_1,
      .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
      .source_clk = UART_SCLK_APB,
  };
  uart_driver_install(CONSOLE_UART_NUM, 256, 0, 0, NULL, 0);
  uart_param_config(CONSOLE_UART_NUM, &uart_config);
  uart_set_pin(CONSOLE_UART_NUM, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE,
               UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

  // 2. Define esp_vfs_t structure
  esp_vfs_t custom_vfs = {
      .flags = ESP_VFS_FLAG_DEFAULT,
      .write = &s_custom_vfs_write,
      .open = &s_custom_vfs_open,
      .close = &s_custom_vfs_close,
      .fstat = NULL,  // Not implemented for this example
      .stat = NULL,   // Not implemented for this example
      .link = NULL,   // Not implemented for this example
      .unlink = NULL, // Not implemented for this example
      .rename = NULL, // Not implemented for this example
  };

  // 3. Register custom VFS
  ESP_ERROR_CHECK(esp_vfs_register("/dev/myconsole", &custom_vfs, NULL));

  // 4. Redirect stdout
  // Close the current stdout stream
  fclose(stdout);
  // Open the custom VFS path and associate it with stdout
  stdout = fopen("/dev/myconsole", "w");
  if (stdout == NULL) {
    ESP_LOGE("VFS", "Failed to redirect stdout to /dev/myconsole");
  } else {
    ESP_LOGI("VFS", "Stdout redirected to /dev/myconsole");
    // Set stdout to be unbuffered
    setvbuf(stdout, NULL, _IONBF, 0);
  }
  printf("Hello from main app_main!\n");

  printf("This should have 'CAVEMAN SAYS: ' prefix.\n");

  int i = 0;
  while (1) {
    printf("Test %d\n", i++);
    /* fflush(stdout); */
    vTaskDelay(pdMS_TO_TICKS(500));
  }

  fflush(stdout);
}
