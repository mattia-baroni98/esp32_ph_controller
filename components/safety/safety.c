#include "safety_supervisor.h"
#include "esp_log.h"

#define TAG "SAFETY"

esp_err_t safety_init(void)
{
    ESP_LOGI(TAG, "Initialized (stub)");
    return ESP_OK;
}

void safety_deinit(void)
{
    ESP_LOGI(TAG, "Deinitialized");
}
