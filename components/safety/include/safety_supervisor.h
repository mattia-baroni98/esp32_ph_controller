#ifndef SAFETY_SUPERVISOR_H
#define SAFETY_SUPERVISOR_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

typedef struct {
    float ph_critical_low;
    float ph_critical_high;
    uint16_t sensor_unstable_threshold_s;
    uint32_t max_consecutive_doses;
    uint32_t max_cumulative_ml_day;
    uint16_t monitor_interval_ms;
} safety_config_t;

typedef enum {
    SAFETY_STATE_NORMAL,
    SAFETY_STATE_WARNING,
    SAFETY_STATE_CRITICAL,
    SAFETY_STATE_LOCKDOWN
} safety_state_t;

typedef enum {
    LOCKDOWN_NONE,
    LOCKDOWN_pH_CRITICAL_LOW,
    LOCKDOWN_pH_CRITICAL_HIGH,
    LOCKDOWN_SENSOR_FAILURE,
    LOCKDOWN_SENSOR_UNSTABLE,
    LOCKDOWN_PUMP_TIMEOUT,
    LOCKDOWN_EXCESSIVE_DOSING,
    LOCKDOWN_CUMULATIVE_LIMIT,
    LOCKDOWN_MANUAL_TRIGGER
} lockdown_reason_t;

typedef struct {
    safety_state_t current_state;
    lockdown_reason_t lockdown_reason;
    uint64_t lockdown_timestamp_ms;
    uint32_t warnings_count;
    uint32_t lockdowns_count;
    bool pumps_blocked;
    char last_error_msg[128];
} safety_status_t;

esp_err_t safety_init(safety_config_t *config);
esp_err_t safety_monitor(float ph_value, bool sensor_valid, bool sensor_stable, bool pump_active);
safety_status_t safety_get_status(void);
bool safety_can_operate(void);
void safety_trigger_lockdown(lockdown_reason_t reason);
esp_err_t safety_reset_lockdown(void);
const char* safety_get_lockdown_reason_str(lockdown_reason_t reason);
void safety_deinit(void);

#endif
