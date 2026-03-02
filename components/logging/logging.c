#include "data_logger.h"
#include "esp_log.h"

#define TAG "LOGGING"

esp_err_t logging_init(void)
{
    ESP_LOGI(TAG, "Initialized (stub)");
    return ESP_OK;
}

void logging_deinit(void)
{
    ESP_LOGI(TAG, "Deinitialized");
}
