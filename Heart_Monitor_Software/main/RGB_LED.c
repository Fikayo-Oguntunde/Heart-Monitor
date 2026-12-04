#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "led_strip.h"
#include "RGB_LED.h"


static const *TAG = "RGB LED";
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

esp_err_t event_color_set(color_state_t color, led_index_t index){
    switch(color){
        case RED:
            if(index!=LED1 && index!=LED2 && index!=LED3){
                ESP_LOGI(TAG, ":LED position index unidentified, CHOOSE[LED1 or  LED2 or LED3]");
                return ESP_ERROR;
            }
            ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, index, RED_red, RED_green, RED_blue));
            break;


        case GREEN:
            if(index!=LED1 && index!=LED2 && index!=LED3){
                ESP_LOGI(TAG, ":LED position index unidentified, CHOOSE[LED1 or  LED2 or LED3]");
                    return ESP_ERROR;
            }
            ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, index, GREEN_red, GREEN_green, GREEN_blue));
            break;


        case BLUE:
            if(index!=LED1 && index!=LED2 && index!=LED3){
                        ESP_LOGI(TAG, ":LED position index unidentified, CHOOSE[LED1 or  LED2 or LED3]");
                        return ESP_ERROR;
            }
            ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, index, BLUE_red, BLUE_green, BLUE_blue));
            break;


        case PURPLE:
            if(index!=LED1 && index!=LED2 && index!=LED3){
                        ESP_LOGI(TAG, ":LED position index unidentified, CHOOSE[LED1 or  LED2 or LED3]");
                        return ESP_ERROR;
            }
            ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, index, PURPLE_red, PURPLE_green, PURPLE_blue));
            break;


        default:
            ESP_LOGI(TAG, ":LED color unidentified, CHOOSE[RED or  GREEN or BLUE or PURPLE]");
            return ESP_ERROR;
            break;    
    }
    
    ESP_LOGI(TAG, ": LEDs color configured");
    return ESP_OK;
}

esp_err_t led_color_flash(void){
    ESP_ERROR_CHECK(led_strip_refresh(led_strip));
    return ESP_OK;
}

esp_err_t led_off_index(led_index_t index){ 
    if(index!=LED1 && index!=LED2 && index!=LED3){
        ESP_LOGI(TAG, ":LED position index unidentified, CHOOSE[LED1 or  LED2 or LED3]");
        return ESP_ERROR;
    }
    
    ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, index, 0, 0, 0));
    ESP_ERROR_CHECK(led_strip_refresh(led_strip));
    ESP_LOGI(TAG, ": LED: " index " turned off");
    return ESP_OK;
}

esp_err_t led_off_all(void){
    ESP_ERROR_CHECK(led_strip_clear(led_strip));
    ESP_LOGI(TAG, ": LEDS Turned off");
    return ESP_OK;
}
