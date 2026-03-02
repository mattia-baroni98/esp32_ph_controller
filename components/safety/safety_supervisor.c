#include "safety_supervisor.h"
#include "esp_log.h"
#include <string.h>

#define TAG "SAFETY"

static safety_config_t g_config = {0};
static safety_status_t g_status = {0};

esp_err_t safety_init(safety_config_t *config)
{
    if (!config) return ESP_ERR_INVALID_ARG;
    memcpy(&g_config, config, sizeof(safety_config_t));
    g_status.current_state = SAFETY_STATE_NORMAL;
    ESP_LOGI(TAG, "Safety supervisor initialized");
    return ESP_OK;
}

esp_err_t safety_monitor(float ph_value, bool sensor_valid, bool sensor_stable, bool pump_active)
{
    if (!sensor_valid) {
        g_status.current_state = SAFETY_STATE_CRITICAL;
        return ESP_FAIL;
    }
    return ESP_OK;
}

safety_status_t safety_get_status(void) { return g_status; }
bool safety_can_operate(void) { return g_status.current_state != SAFETY_STATE_LOCKDOWN; }
void safety_trigger_lockdown(lockdown_reason_t reason) { g_status.lockdown_reason = reason; g_status.current_state = SAFETY_STATE_LOCKDOWN; }
esp_err_t safety_reset_lockdown(void) { g_status.current_state = SAFETY_STATE_NORMAL; return ESP_OK; }
const char* safety_get_lockdown_reason_str(lockdown_reason_t reason) { return "LOCKDOWN"; }
void safety_deinit(void) {}
