#include "ble_manager.h"
#include "esp_log.h"

#define TAG "BLE"

esp_err_t ble_init(void) { ESP_LOGI(TAG, "BLE initialized"); return ESP_OK; }
void ble_deinit(void) { ESP_LOGI(TAG, "BLE deinitialized"); }
