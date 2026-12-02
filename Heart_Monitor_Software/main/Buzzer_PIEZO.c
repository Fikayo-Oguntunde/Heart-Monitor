#include "Buzzer_PIEZO.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"

static const char *TAG = "AUDIO";

// duty_GN means duty_(General notation), with values from 0 to 100 

static esp_err_t Audio(void){ // duty value from 0 to 100
    ledc_channel_config_t pwm_channel = {
        .gpio_num = AUDIO_PWM,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 8192, //50% duty cycle
        .hpoint = HPOINT_RANGE,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&pwm_channel));

    ledc_timer_config_t pwm_timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = DUTY_RESOLUTION,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = FREQ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&pwm_timer)); 

    return ESP_OK;
}

static esp_err_t Audio_STOP(void){
ESP_ERROR_CHECK(ledc_stop(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0))
return ESP_OK;
}

void Audio_BOOT(void){ // This is the Audio sound when the device is initially turned on [3 long beeps]
    ESP_LOGI(TAG, "Device is being powered on")
    for(int i =0; i< BEEP1; i++){
        ESP_ERROR_CHECK(Audio());
        vTaskDelay(pdMS_TO_TICKS(1000));
        ESP_ERROR_CHECK(Audio_STOP());
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void Audio_PPG(void){
    ESP_LOGI(TAG, "MAX30101 PPG has been activated")
    for(int i =0; i< BEEP1; i++){
        ESP_ERROR_CHECK(Audio());
        vTaskDelay(pdMS_TO_TICKS(250));
        ESP_ERROR_CHECK(Audio_STOP());
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}

void Audio_EVENT(void){
    ESP_LOGI(TAG, "Event occurred")
    for(int i =0; i < BEEP2; i++){
        ESP_ERROR_CHECK(Audio());
        vTaskDelay(pdMS_TO_TICKS(500));
        ESP_ERROR_CHECK(Audio_STOP());
    }
}

void Audio_Alarm(void){
    ESP_LOGI(TAG, "Alarm has been triggered")
    for(int j =0; j < ALARM_RINGS; j++){
        for(int i =0; i< BEEP1; i++){
            ESP_ERROR_CHECK(Audio());
            vTaskDelay(pdMS_TO_TICKS(1000));
            ESP_ERROR_CHECK(Audio_STOP());
            vTaskDelay(pdMS_TO_TICKS(250))
        }
        for(int i =0; i< BEEP2; i++){
            ESP_ERROR_CHECK(Audio());
            vTaskDelay(pdMS_TO_TICKS(250));
            ESP_ERROR_CHECK(Audio_STOP());
            vTaskDelay(pdMS_TO_TICKS(250));
        }
    }
    ESP_LOGI(TAG, "Alarm has ended")
}

