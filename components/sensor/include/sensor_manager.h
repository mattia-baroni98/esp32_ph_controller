#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "driver/adc.h"

typedef struct {
    adc1_channel_t adc_channel;
    uint16_t adc_samples;
    float calibration_offset;
    float calibration_scale;
    uint16_t stability_threshold;
    uint16_t stability_window_ms;
} sensor_config_t;

typedef struct {
    float ph_value;
    bool is_valid;
    bool is_stable;
    uint64_t timestamp_ms;
    float ph_derivative;
    uint16_t adc_raw;
} sensor_reading_t;

typedef enum {
    SENSOR_STATE_UNINITIALIZED,
    SENSOR_STATE_CALIBRATING,
    SENSOR_STATE_READING,
    SENSOR_STATE_UNSTABLE,
    SENSOR_STATE_ERROR,
    SENSOR_STATE_DISCONNECTED
} sensor_state_t;

esp_err_t sensor_init(sensor_config_t *config);
esp_err_t sensor_read(sensor_reading_t *reading);
sensor_state_t sensor_get_state(void);
esp_err_t sensor_calibrate(float ph_point1, float ph_point2,
                           float voltage_point1, float voltage_point2);
esp_err_t sensor_reset(void);
void sensor_deinit(void);

#endif
