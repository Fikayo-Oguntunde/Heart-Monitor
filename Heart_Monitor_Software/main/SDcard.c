#include "driver/sdspi_host.h"

#define GPIO_CS GPIO_NUM_16
sdspi_device_config_t sd_device= {

    .host_id = SPI1_HOST,
    .gpio_cs = GPIO_CS,
    .gpio_cd = GPIO_NUM_NC,
    .gpio_wp = GPIO_NUM_NC,
    .gpio_int = ,
    .gpio_wp_polarity = ,
    .duty_cycle_pos = ,
    .wait_for_miso = ,
};