#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

#include "esp_system.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_timer.h"
#include "esp_chip_info.h"

#include "nvs_flash.h"

#include "sensor_manager.h"
#include "dosing_controller.h"
#include "safety_supervisor.h"
#include "data_logger.h"
#include "system_config.h"

#define TAG "MAIN"

typedef enum {
    SYSTEM_STATE_INIT,
    SYSTEM_STATE_SELF_TEST,
    SYSTEM_STATE_IDLE,
    SYSTEM_STATE_DOSING,
    SYSTEM_STATE_STABILIZING,
    SYSTEM_STATE_ERROR,
    SYSTEM_STATE_LOCKDOWN,
    SYSTEM_STATE_MAINTENANCE
} system_state_t;

typedef struct {
    system_state_t current_state;
    uint64_t uptime_ms;
    uint32_t cycle_count;
    bool sensor_ready;
    bool dosing_ready;
    bool safety_ready;
    bool logger_ready;
} system_context_t;

static system_context_t g_sys = {0};
static TaskHandle_t g_sensor_task = NULL;
static TaskHandle_t g_dosing_task = NULL;
static TaskHandle_t g_safety_task = NULL;
static TaskHandle_t g_watchdog_task = NULL;

static QueueHandle_t g_sensor_queue = NULL;
static SemaphoreHandle_t g_system_state_mutex = NULL;

static esp_err_t nvs_init(void)
{
    ESP_LOGI(TAG, "Initializing NVS...");
    esp_err_t ret = nvs_flash_init();
    
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_LOGW(TAG, "NVS partition needs erasing");
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    
    ESP_ERROR_CHECK(ret);
    ESP_LOGI(TAG, "NVS initialized OK");
    return ESP_OK;
}

static esp_err_t ipc_init(void)
{
    ESP_LOGI(TAG, "Initializing IPC structures...");
    
    g_sensor_queue = xQueueCreate(10, sizeof(sensor_reading_t));
    if (!g_sensor_queue) {
        ESP_LOGE(TAG, "Failed to create sensor queue");
        return ESP_ERR_NO_MEM;
    }
    
    g_system_state_mutex = xSemaphoreCreateMutex();
    if (!g_system_state_mutex) {
        ESP_LOGE(TAG, "Failed to create state mutex");
        return ESP_ERR_NO_MEM;
    }
    
    ESP_LOGI(TAG, "IPC initialized OK");
    return ESP_OK;
}

static esp_err_t system_self_test(void)
{
    ESP_LOGI(TAG, "=== SYSTEM SELF-TEST ===");
    
    ESP_LOGI(TAG, "[*] Testing Sensor Manager...");
    sensor_config_t sensor_cfg = {
        .adc_channel = ADC1_CHANNEL_0,
        .adc_samples = 64,
        .calibration_offset = 0.0f,
        .calibration_scale = 1.0f,
        .stability_threshold = 50,
        .stability_window_ms = 5000
    };
    
    if (sensor_init(&sensor_cfg) != ESP_OK) {
        ESP_LOGE(TAG, "[✗] Sensor init failed");
        return ESP_FAIL;
    }
    ESP_LOGI(TAG, "[✓] Sensor Manager OK");
    g_sys.sensor_ready = true;
    
    ESP_LOGI(TAG, "[*] Testing Dosing Controller...");
    dosing_config_t dosing_cfg = {
        .pump_acid_gpio = GPIO_NUM_16,
        .pump_base_gpio = GPIO_NUM_17,
        .pump_timeout_ms = 10000,
        .pump_flow_ml_per_min = 70,
        .max_dose_ml = 12,
        .max_dose_per_hour_ml = 100,
        .max_dose_per_day_ml = 500,
        .hysteresis_ph = 0.2f,
        .ph_target = 7.0f,
        .ph_deadzone = 0.05f
    };
    
    if (dosing_init(&dosing_cfg) != ESP_OK) {
        ESP_LOGE(TAG, "[✗] Dosing init failed");
        return ESP_FAIL;
    }
    ESP_LOGI(TAG, "[✓] Dosing Controller OK");
    g_sys.dosing_ready = true;
    
    ESP_LOGI(TAG, "[*] Testing Safety Supervisor...");
    safety_config_t safety_cfg = {
        .ph_critical_low = 5.0f,
        .ph_critical_high = 10.0f,
        .sensor_unstable_threshold_s = 300,
        .max_consecutive_doses = 10,
        .max_cumulative_ml_day = 500,
        .monitor_interval_ms = 1000
    };
    
    if (safety_init(&safety_cfg) != ESP_OK) {
        ESP_LOGE(TAG, "[✗] Safety Supervisor init failed");
        return ESP_FAIL;
    }
    ESP_LOGI(TAG, "[✓] Safety Supervisor OK");
    g_sys.safety_ready = true;
    
    ESP_LOGI(TAG, "[*] Testing Data Logger...");
    if (logger_init() != ESP_OK) {
        ESP_LOGE(TAG, "[✗] Logger init failed");
        return ESP_FAIL;
    }
    ESP_LOGI(TAG, "[✓] Data Logger OK");
    g_sys.logger_ready = true;
    
    ESP_LOGI(TAG, "=== SELF-TEST PASSED ===\n");
    return ESP_OK;
}

static void sensor_task(void *pvParameter)
{
    ESP_LOGI(TAG, "Sensor Task started");
    sensor_reading_t reading = {0};
    
    while (1) {
        if (sensor_read(&reading) == ESP_OK) {
            if (xQueueSend(g_sensor_queue, &reading, pdMS_TO_TICKS(100)) != pdPASS) {
                ESP_LOGW(TAG, "Sensor queue full");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void dosing_task(void *pvParameter)
{
    ESP_LOGI(TAG, "Dosing Task started");
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

static void safety_task(void *pvParameter)
{
    ESP_LOGI(TAG, "Safety Task started");
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void watchdog_task(void *pvParameter)
{
    ESP_LOGI(TAG, "Watchdog Task started");
    while (1) {
        g_sys.uptime_ms += 10000;
        g_sys.cycle_count++;
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}

void app_main(void)
{
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
    
    printf("\n");
    printf("================================================\n");
    printf("  ESP32 pH Controller – Versión 3.0 Comercial\n");
    printf("================================================\n");
    printf("Build date: %s %s\n", __DATE__, __TIME__);
    printf("Chip: %s\n", esp_chip_model_to_name(chip_info.model));
    printf("Cores: %d\n", chip_info.cores);
    printf("================================================\n\n");
    
    ESP_LOGI(TAG, "Initializing system...");
    
    nvs_init();
    
    if (ipc_init() != ESP_OK) {
        ESP_LOGE(TAG, "IPC initialization failed");
        esp_restart();
    }
    
    g_sys.current_state = SYSTEM_STATE_SELF_TEST;
    if (system_self_test() != ESP_OK) {
        ESP_LOGE(TAG, "Self-test failed");
        g_sys.current_state = SYSTEM_STATE_LOCKDOWN;
        esp_restart();
    }
    
    g_sys.current_state = SYSTEM_STATE_IDLE;
    
    xTaskCreatePinnedToCore(sensor_task, "sensor_task", 4096, NULL, 5, &g_sensor_task, 0);
    xTaskCreatePinnedToCore(dosing_task, "dosing_task", 4096, NULL, 4, &g_dosing_task, 1);
    xTaskCreatePinnedToCore(safety_task, "safety_task", 4096, NULL, 6, &g_safety_task, 0);
    xTaskCreatePinnedToCore(watchdog_task, "watchdog_task", 2048, NULL, 2, &g_watchdog_task, 1);
    
    ESP_LOGI(TAG, "=== SYSTEM READY ===");
    
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(60000));
    }
}
