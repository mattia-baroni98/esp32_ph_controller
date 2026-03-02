#include "dosing_controller.h"
#include "esp_log.h"
#include <string.h>

#define TAG "DOSING"

static dosing_config_t g_config = {0};

esp_err_t dosing_init(dosing_config_t *config)
{
    if (!config) return ESP_ERR_INVALID_ARG;
    memcpy(&g_config, config, sizeof(dosing_config_t));
    ESP_LOGI(TAG, "Dosing controller initialized");
    return ESP_OK;
}

uint16_t dosing_calculate_dose(float current_ph, float target_ph)
{
    float diff = current_ph - target_ph;
    if (fabsf(diff) < 0.05f) return 0;
    return 1000;
}

esp_err_t dosing_activate_pump(pump_type_t pump, uint16_t activation_time_ms)
{
    ESP_LOGI(TAG, "Pump %d activated for %d ms", pump, activation_time_ms);
    return ESP_OK;
}

esp_err_t dosing_stop_pump(void)
{
    ESP_LOGI(TAG, "Pump stopped");
    return ESP_OK;
}

dosing_status_t dosing_get_status(void)
{
    dosing_status_t status = {0};
    status.active_pump = PUMP_OFF;
    return status;
}

bool dosing_check_safety_limits(pump_type_t pump, uint16_t ml_volume)
{
    return true;
}

void dosing_reset_daily_counters(void) {}
void dosing_deinit(void) {}
