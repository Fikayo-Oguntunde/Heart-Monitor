#ifndef BUZZER_PIEZO_H
#define BUZZER_PIEZO_H

#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"

#define AUDIO_PWM GPIO7
#define FREQ  4 * 1000
#define DUTY_RESOLUTION LEDC_TIMER_14_BIT
#define HPOINT_RANGE 0

//BEEP configs: the number of beeps per sounds
#define BEEP1 3
#define BEEP2 1

//Alarm config
#define ALARM_RINGS 3


void Audio_BOOT(void);

void Audio_PPG(void);

void Audio_EVENT(void);

void Audio_Alarm(void);

#endif