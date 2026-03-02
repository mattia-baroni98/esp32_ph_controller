#ifndef COMMUNICATION_MANAGER_H
#define COMMUNICATION_MANAGER_H

#include "esp_err.h"

esp_err_t communication_init(void);
void communication_deinit(void);

#endif
