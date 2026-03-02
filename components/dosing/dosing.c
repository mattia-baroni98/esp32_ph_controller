#include "dosing_controller.h"
#include "esp_log.h"

#define TAG "DOSING"

esp_err_t dosing_init(void)
{
    ESP_LOGI(TAG, "Initialized (stub)");
    return ESP_OK;
}

void dosing_deinit(void)
{
    ESP_LOGI(TAG, "Deinitialized");
}
