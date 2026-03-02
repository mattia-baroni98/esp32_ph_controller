#include "data_logger.h"
#include "esp_log.h"

#define TAG "LOGGER"

esp_err_t logger_init(void) { ESP_LOGI(TAG, "Logger initialized"); return ESP_OK; }
esp_err_t logger_log_ph(float ph_value, bool is_valid, bool is_stable) { ESP_LOGI(TAG, "pH: %.2f", ph_value); return ESP_OK; }
esp_err_t logger_log_dose(uint16_t ml_volume, const char *pump_type) { ESP_LOGI(TAG, "Dose: %u mL", ml_volume); return ESP_OK; }
esp_err_t logger_log_event(log_type_t type, log_level_t level, const char *message) { ESP_LOGI(TAG, "Event: %s", message); return ESP_OK; }
log_statistics_t logger_get_statistics(void) { log_statistics_t s = {0}; return s; }
uint32_t logger_read_entries(log_entry_t *buffer, uint32_t max_entries) { return 0; }
esp_err_t logger_export_json(const char *filepath) { return ESP_OK; }
esp_err_t logger_cleanup(uint16_t days_to_keep) { return ESP_OK; }
void logger_deinit(void) {}
