#include "communication_manager.h"
#include "esp_log.h"

#define TAG "COMMUNICATION"

esp_err_t communication_init(void)
{
    ESP_LOGI(TAG, "Initialized (stub)");
    return ESP_OK;
}

void communication_deinit(void)
{
    ESP_LOGI(TAG, "Deinitialized");
}
