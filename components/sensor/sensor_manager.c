#include "sensor_manager.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "driver/adc.h"
#include "esp_adc_cal.h"
#include <math.h>
#include <string.h>

#define TAG "SENSOR"
#define SENSOR_SAMPLES 64
#define MOVING_AVG_SIZE 16
#define pH_MIN 0.0f
#define pH_MAX 14.0f

typedef struct {
    sensor_config_t config;
    sensor_state_t state;
    float calibration_offset;
    float calibration_scale;
    float ph_history[MOVING_AVG_SIZE];
    uint16_t history_index;
    bool history_full;
    uint64_t last_stable_time_ms;
    uint32_t unstable_duration_ms;
    esp_adc_cal_characteristics_t adc_chars;
} sensor_context_t;

static sensor_context_t g_sensor = {0};

esp_err_t sensor_init(sensor_config_t *config)
{
    if (!config) return ESP_ERR_INVALID_ARG;
    
    ESP_LOGI(TAG, "Initializing sensor...");
    
    memcpy(&g_sensor.config, config, sizeof(sensor_config_t));
    g_sensor.state = SENSOR_STATE_READING;
    g_sensor.calibration_offset = config->calibration_offset;
    g_sensor.calibration_scale = config->calibration_scale;
    
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(g_sensor.config.adc_channel, ADC_ATTEN_DB_11);
    
    esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_11, ADC_WIDTH_BIT_12,
                             1100, &g_sensor.adc_chars);
    
    return ESP_OK;
}

static float raw_to_voltage(uint16_t raw)
{
    uint32_t voltage_mv = esp_adc_cal_raw_to_voltage(raw, &g_sensor.adc_chars);
    return (float)voltage_mv / 1000.0f;
}

static float voltage_to_ph(float voltage)
{
    float ph = (voltage / 3.3f) * 14.0f;
    ph = ph * g_sensor.calibration_scale + g_sensor.calibration_offset;
    if (ph < pH_MIN) ph = pH_MIN;
    if (ph > pH_MAX) ph = pH_MAX;
    return ph;
}

static float calculate_moving_average(void)
{
    float sum = 0.0f;
    uint16_t count = g_sensor.history_full ? MOVING_AVG_SIZE : g_sensor.history_index;
    for (uint16_t i = 0; i < count; i++) {
        sum += g_sensor.ph_history[i];
    }
    return sum / count;
}

static bool check_stability(float current_ph, float avg_ph)
{
    float max_diff = fabsf(current_ph - avg_ph);
    if (max_diff < 0.1f) {
        g_sensor.last_stable_time_ms = esp_timer_get_time() / 1000;
        g_sensor.unstable_duration_ms = 0;
        return true;
    }
    return false;
}

esp_err_t sensor_read(sensor_reading_t *reading)
{
    if (!reading) return ESP_ERR_INVALID_ARG;
    if (g_sensor.state != SENSOR_STATE_READING) {
        reading->is_valid = false;
        return ESP_FAIL;
    }
    
    uint32_t adc_sum = 0;
    for (int i = 0; i < SENSOR_SAMPLES; i++) {
        adc_sum += adc1_get_raw(g_sensor.config.adc_channel);
    }
    uint16_t adc_raw = adc_sum / SENSOR_SAMPLES;
    
    float voltage = raw_to_voltage(adc_raw);
    float ph = voltage_to_ph(voltage);
    
    g_sensor.ph_history[g_sensor.history_index] = ph;
    g_sensor.history_index = (g_sensor.history_index + 1) % MOVING_AVG_SIZE;
    if (g_sensor.history_index == 0) {
        g_sensor.history_full = true;
    }
    
    float ph_avg = calculate_moving_average();
    bool is_stable = check_stability(ph, ph_avg);
    
    reading->ph_value = ph_avg;
    reading->adc_raw = adc_raw;
    reading->timestamp_ms = esp_timer_get_time() / 1000;
    reading->is_valid = (voltage >= 0.0f && voltage <= 3.3f);
    reading->is_stable = is_stable && g_sensor.history_full;
    reading->ph_derivative = 0.0f;
    
    return ESP_OK;
}

sensor_state_t sensor_get_state(void) { return g_sensor.state; }
esp_err_t sensor_calibrate(float ph_point1, float ph_point2, float voltage_point1, float voltage_point2)
{
    if (voltage_point1 == voltage_point2) return ESP_ERR_INVALID_ARG;
    g_sensor.calibration_scale = (ph_point2 - ph_point1) / (voltage_point2 - voltage_point1);
    g_sensor.calibration_offset = ph_point1 - (g_sensor.calibration_scale * voltage_point1);
    return ESP_OK;
}
esp_err_t sensor_reset(void) { return ESP_OK; }
void sensor_deinit(void) { g_sensor.state = SENSOR_STATE_UNINITIALIZED; }
