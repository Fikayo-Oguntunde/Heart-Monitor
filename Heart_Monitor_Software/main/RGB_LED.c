#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"

#define LED_DATA GPIO_NUM_3
#define NUM_LED 3
#define LED_MODEL LED_MODEL_WS2812
#define RMT_RESOLUTION 10 * 1000 * 1000

led_strip_config_t strip_config = {
    .strip_gpio_num = LED_DATA,
    .max_leds = NUM_LED,
    .led_model = LED_MODEL,
    .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
    .flags = {
        .invert_out = false,
    }
};

led_strip_rmt_config_t rmt_config = {
    .clk_src = RMT_CLK_SRC_DEFAULT,
    .resolution_hz = RMT_RESOLUTION,
    .mem_block_symbols = 0;
    .flags = {
        .with_dma = false,
    }
}

led_strip_handle_t led_strip = NULL;
ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));

led_strip_set_pixel(led_strip, index, red, green, blue)
led_strip_refresh(led_strip)
led_strip_clear(led_strip)