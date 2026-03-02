#include "wifi_manager.h"
#include "esp_log.h"

#define TAG "WIFI"

esp_err_t wifi_init(void) { ESP_LOGI(TAG, "WiFi initialized"); return ESP_OK; }
void wifi_deinit(void) { ESP_LOGI(TAG, "WiFi deinitialized"); }
