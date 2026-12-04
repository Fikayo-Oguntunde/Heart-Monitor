#define LED_DATA GPIO_NUM_3
#define NUM_LED 3
#define LED_MODEL LED_MODEL_WS2812
#define RMT_RESOLUTION 10 * 1000 * 1000

// Color Configurations 
#define RED_red 182
#define RED_green 8
#define RED_blue 8

#define GREEN_red 12
#define GREEN_green 174
#define GREEN_blue 49

#define BLUE_red 12
#define BLUE_green 89
#define BLUE_blue 174

#define PURPLE_red 137
#define PURPLE_green 12
#define PURPLE_blue 174


typedef enum{
    RED,
    GREEN, 
    BLUE,
    PURPLE
} color_state_t;

typedef enum{
    LED1 = 0,
    LED2 = 1,
    LED3 = 2
} led_index_t;

static const TAG = "RGB LED";
esp_err_t event_color_set(color_state_t color, led_index_t index); // This sets the color but doesnt actually make the LEDs change run: 