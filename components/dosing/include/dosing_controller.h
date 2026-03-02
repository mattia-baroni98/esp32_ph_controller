#ifndef DOSING_CONTROLLER_H
#define DOSING_CONTROLLER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "driver/gpio.h"

typedef struct {
    gpio_num_t pump_acid_gpio;
    gpio_num_t pump_base_gpio;
    uint16_t pump_timeout_ms;
    uint16_t pump_flow_ml_per_min;
    uint16_t max_dose_ml;
    uint16_t max_dose_per_hour_ml;
    uint16_t max_dose_per_day_ml;
    float hysteresis_ph;
    float ph_target;
    float ph_deadzone;
} dosing_config_t;

typedef enum {
    PUMP_ACID,
    PUMP_BASE,
    PUMP_OFF
} pump_type_t;

typedef struct {
    pump_type_t active_pump;
    uint16_t activation_time_ms;
    bool can_activate;
    uint32_t doses_today;
    uint32_t ml_delivered_today;
    uint32_t ml_delivered_hour;
} dosing_status_t;

esp_err_t dosing_init(dosing_config_t *config);
uint16_t dosing_calculate_dose(float current_ph, float target_ph);
esp_err_t dosing_activate_pump(pump_type_t pump, uint16_t activation_time_ms);
esp_err_t dosing_stop_pump(void);
dosing_status_t dosing_get_status(void);
bool dosing_check_safety_limits(pump_type_t pump, uint16_t ml_volume);
void dosing_reset_daily_counters(void);
void dosing_deinit(void);

#endif
