idf_component_register(SRCS "main.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_system esp_timer freertos nvs_flash
                                sensor dosing safety logging communication config)
