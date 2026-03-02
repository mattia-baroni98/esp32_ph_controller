#ifndef DATA_LOGGER_H
#define DATA_LOGGER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

typedef enum {
    LOG_TYPE_pH_READING,
    LOG_TYPE_DOSE_ACTIVATED,
    LOG_TYPE_DOSE_COMPLETED,
    LOG_TYPE_SENSOR_ERROR,
    LOG_TYPE_PUMP_ERROR,
    LOG_TYPE_SAFETY_WARNING,
    LOG_TYPE_LOCKDOWN_TRIGGERED,
    LOG_TYPE_CONFIG_CHANGED,
    LOG_TYPE_CALIBRATION
} log_type_t;

typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_CRITICAL
} log_level_t;

typedef struct {
    uint64_t timestamp_ms;
    log_type_t type;
    log_level_t level;
    float ph_value;
    uint16_t dose_ml;
    char message[256];
    uint32_t sequence_number;
} log_entry_t;

typedef struct {
    uint32_t total_entries;
    uint32_t total_doses;
    uint32_t total_ml_delivered;
    uint32_t error_count;
    uint32_t lockdown_count;
    uint64_t uptime_seconds;
} log_statistics_t;

esp_err_t logger_init(void);
esp_err_t logger_log_ph(float ph_value, bool is_valid, bool is_stable);
esp_err_t logger_log_dose(uint16_t ml_volume, const char *pump_type);
esp_err_t logger_log_event(log_type_t type, log_level_t level, const char *message);
log_statistics_t logger_get_statistics(void);
uint32_t logger_read_entries(log_entry_t *buffer, uint32_t max_entries);
esp_err_t logger_export_json(const char *filepath);
esp_err_t logger_cleanup(uint16_t days_to_keep);
void logger_deinit(void);

#endif
