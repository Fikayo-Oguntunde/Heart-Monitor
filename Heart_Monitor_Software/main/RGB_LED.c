#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"

#define LED_DATA GPIO_NUM_3

led_strip_config_t strip_config = {
    .strip_gpio_num = ,
    .max_leds = ,
    .led_model = ,
    .color_component_format = ,
    .flags = {
        .invert_out = ,
    }
};

led_strip_rmt_config_t rmt_config = {
    .clk_src = ,
    .resolution_hz = 
    .mem_block_symbols = 
    .flags = {
        .with_dma = false,
    }
}